#include "camera/backends/gphoto2/GPhoto2Backend.h"

#include <gphoto2/gphoto2.h>

#include <QLoggingCategory>
#include <QProcess>
#include <QThread>

#include <cstring>

Q_LOGGING_CATEGORY(lcGPhoto2, "orc.backend.gphoto2")

namespace orc {

namespace {

struct ScopedCameraList {
    CameraList* list = nullptr;
    ~ScopedCameraList() {
        if (list) {
            gp_list_free(list);
        }
    }
};

struct ScopedCameraFile {
    CameraFile* file = nullptr;
    ~ScopedCameraFile() {
        if (file) {
            gp_file_free(file);
        }
    }
};

struct ScopedWidget {
    CameraWidget* root = nullptr;
    ~ScopedWidget() {
        if (root) {
            gp_widget_free(root);
        }
    }
};

} // namespace

GPhoto2Backend::GPhoto2Backend()
    : context_(gp_context_new()) {}

GPhoto2Backend::~GPhoto2Backend() {
    std::lock_guard<std::mutex> lock(mutex_);
    closeSessionLocked();
    if (context_) {
        gp_context_unref(context_);
        context_ = nullptr;
    }
}

QList<CameraDeviceInfo> GPhoto2Backend::detectCameras(CameraResult& outResult) {
    std::lock_guard<std::mutex> lock(mutex_);
    QList<CameraDeviceInfo> devices;

    ScopedCameraList list;
    int rc = gp_list_new(&list.list);
    if (rc < GP_OK) {
        outResult = translateError(rc, QStringLiteral("allocate camera list"));
        return devices;
    }

    rc = gp_camera_autodetect(list.list, context_);
    if (rc < GP_OK) {
        outResult = translateError(rc, QStringLiteral("detect cameras"));
        return devices;
    }

    const int count = gp_list_count(list.list);
    for (int i = 0; i < count; ++i) {
        const char* name = nullptr;
        const char* port = nullptr;
        if (gp_list_get_name(list.list, i, &name) == GP_OK &&
            gp_list_get_value(list.list, i, &port) == GP_OK) {
            devices.append({
                QString::fromUtf8(name ? name : "Unknown Camera"),
                QString::fromUtf8(port ? port : "")
            });
        }
    }

    outResult = CameraResult::success();
    return devices;
}

CameraResult GPhoto2Backend::connectCamera(const QString& port) {
    std::lock_guard<std::mutex> lock(mutex_);
    closeSessionLocked();

    ScopedCameraList detected;
    int rc = gp_list_new(&detected.list);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("prepare detection"));
    }

    rc = gp_camera_autodetect(detected.list, context_);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("detect camera"));
    }

    const int count = gp_list_count(detected.list);
    if (count == 0) {
        return CameraResult::failure(
            CameraErrorCode::DeviceNotFound,
            QStringLiteral("No camera detected via USB. Check that the camera is powered on and connected."));
    }

    QString targetModel;
    QString targetPort = port;
    for (int i = 0; i < count; ++i) {
        const char* name = nullptr;
        const char* portVal = nullptr;
        gp_list_get_name(detected.list, i, &name);
        gp_list_get_value(detected.list, i, &portVal);
        const QString qPort = QString::fromUtf8(portVal ? portVal : "");
        if (targetPort.isEmpty() || qPort == targetPort) {
            targetModel = QString::fromUtf8(name ? name : "Camera");
            targetPort = qPort;
            break;
        }
    }

    if (targetModel.isEmpty()) {
        return CameraResult::failure(
            CameraErrorCode::DeviceNotFound,
            QStringLiteral("Selected camera port (%1) is no longer available.").arg(port));
    }

    rc = openAndInitLocked(targetModel, targetPort);
#ifdef Q_OS_MACOS
    if (rc == GP_ERROR_IO_USB_CLAIM) {
        qCInfo(lcGPhoto2) << "USB interface claimed by macOS ptpcamerad; releasing and retrying once...";
        closeSessionLocked();
        QProcess::execute(QStringLiteral("killall"), {QStringLiteral("-9"), QStringLiteral("ptpcamerad")});
        QThread::msleep(400);

        ScopedCameraList refreshed;
        if (gp_list_new(&refreshed.list) >= GP_OK &&
            gp_camera_autodetect(refreshed.list, context_) >= GP_OK &&
            gp_list_count(refreshed.list) > 0) {
            const char* freshName = nullptr;
            const char* freshPort = nullptr;
            gp_list_get_name(refreshed.list, 0, &freshName);
            gp_list_get_value(refreshed.list, 0, &freshPort);
            if (freshName && freshPort) {
                targetModel = QString::fromUtf8(freshName);
                targetPort = QString::fromUtf8(freshPort);
            }
        }
        rc = openAndInitLocked(targetModel, targetPort);
    }
#endif

    if (rc < GP_OK) {
        closeSessionLocked();
        return translateError(rc, QStringLiteral("connect to %1").arg(targetModel));
    }

    connectedDevice_ = {targetModel, targetPort};
    qCInfo(lcGPhoto2) << "Connected to" << targetModel << "on" << targetPort;
    return CameraResult::success();
}

int GPhoto2Backend::openAndInitLocked(const QString& targetModel, const QString& targetPort) {
    int rc = gp_camera_new(&camera_);
    if (rc < GP_OK || !camera_) {
        camera_ = nullptr;
        return rc;
    }

    // Bind camera to the specific USB port and model abilities.
    GPPortInfoList* portInfoList = nullptr;
    if (gp_port_info_list_new(&portInfoList) >= GP_OK && portInfoList) {
        gp_port_info_list_load(portInfoList);
        const QByteArray portUtf8 = targetPort.toUtf8();
        const int portIdx = gp_port_info_list_lookup_path(portInfoList, portUtf8.constData());
        if (portIdx >= 0) {
            GPPortInfo portInfo;
            if (gp_port_info_list_get_info(portInfoList, portIdx, &portInfo) >= GP_OK) {
                gp_camera_set_port_info(camera_, portInfo);
            }
        }
        gp_port_info_list_free(portInfoList);
    }

    CameraAbilitiesList* abilitiesList = nullptr;
    if (gp_abilities_list_new(&abilitiesList) >= GP_OK && abilitiesList) {
        gp_abilities_list_load(abilitiesList, context_);
        const QByteArray modelUtf8 = targetModel.toUtf8();
        const int modelIdx = gp_abilities_list_lookup_model(abilitiesList, modelUtf8.constData());
        if (modelIdx >= 0) {
            CameraAbilities abilities;
            if (gp_abilities_list_get_abilities(abilitiesList, modelIdx, &abilities) >= GP_OK) {
                gp_camera_set_abilities(camera_, abilities);
            }
        }
        gp_abilities_list_free(abilitiesList);
    }

    return gp_camera_init(camera_, context_);
}

void GPhoto2Backend::disconnectCamera() {
    std::lock_guard<std::mutex> lock(mutex_);
    closeSessionLocked();
}

bool GPhoto2Backend::isConnected() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return camera_ != nullptr;
}

CameraDeviceInfo GPhoto2Backend::connectedDevice() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return connectedDevice_;
}

CameraResult GPhoto2Backend::capturePreviewFrame(QByteArray& outJpeg) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!camera_) {
        return CameraResult::failure(CameraErrorCode::DeviceNotFound, QStringLiteral("Camera is not connected."));
    }

    ScopedCameraFile file;
    int rc = gp_file_new(&file.file);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("allocate preview buffer"));
    }

    rc = gp_camera_capture_preview(camera_, file.file, context_);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("capture Live View frame"));
    }

    const char* data = nullptr;
    unsigned long size = 0;
    rc = gp_file_get_data_and_size(file.file, &data, &size);
    if (rc < GP_OK || !data || size == 0) {
        return CameraResult::failure(CameraErrorCode::TransferFailed, QStringLiteral("Received empty preview frame."));
    }

    outJpeg = QByteArray(data, static_cast<qsizetype>(size));
    return CameraResult::success();
}

CameraResult GPhoto2Backend::captureImage(CaptureResult& outCapture) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!camera_) {
        return CameraResult::failure(CameraErrorCode::DeviceNotFound, QStringLiteral("Camera is not connected."));
    }

    CameraFilePath path{};
    int rc = gp_camera_capture(camera_, GP_CAPTURE_IMAGE, &path, context_);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("trigger shutter"));
    }

    ScopedCameraFile file;
    rc = gp_file_new(&file.file);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("allocate download buffer"));
    }

    rc = gp_camera_file_get(camera_, path.folder, path.name, GP_FILE_TYPE_NORMAL, file.file, context_);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("download captured photo"));
    }

    const char* data = nullptr;
    unsigned long size = 0;
    rc = gp_file_get_data_and_size(file.file, &data, &size);
    if (rc < GP_OK || !data || size == 0) {
        return CameraResult::failure(CameraErrorCode::TransferFailed, QStringLiteral("Downloaded photo data is empty."));
    }

    outCapture.imageData = QByteArray(data, static_cast<qsizetype>(size));
    outCapture.suggestedFilename = QString::fromUtf8(path.name);
    const char* mime = nullptr;
    if (gp_file_get_mime_type(file.file, &mime) == GP_OK && mime) {
        outCapture.mimeType = QString::fromUtf8(mime);
    }

    // Never auto-delete files stored on a memory card; only clear Internal RAM captures.
    if (std::strcmp(path.folder, "/") == 0 && std::strncmp(path.name, "capt", 4) == 0) {
        gp_camera_file_delete(camera_, path.folder, path.name, context_);
    }

    return CameraResult::success();
}

CameraResult GPhoto2Backend::getParameter(const QString& key, CameraParameter& outParam) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!camera_) {
        return CameraResult::failure(CameraErrorCode::DeviceNotFound, QStringLiteral("Camera is not connected."));
    }

    ScopedWidget root;
    int rc = gp_camera_get_config(camera_, &root.root, context_);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("read camera config"));
    }

    CameraWidget* widget = nullptr;
    const QByteArray keyUtf8 = key.toUtf8();
    rc = gp_widget_get_child_by_name(root.root, keyUtf8.constData(), &widget);
    if (rc < GP_OK || !widget) {
        outParam = {key, key, {}, {}, true, false};
        return CameraResult::failure(
            CameraErrorCode::NotSupported,
            QStringLiteral("Parameter '%1' is not supported by this camera.").arg(key));
    }

    const char* label = nullptr;
    gp_widget_get_label(widget, &label);
    int readonlyFlag = 0;
    gp_widget_get_readonly(widget, &readonlyFlag);

    outParam.key = key;
    outParam.label = label ? QString::fromUtf8(label) : key;
    outParam.readOnly = (readonlyFlag != 0);
    outParam.supported = true;
    outParam.choices.clear();

    CameraWidgetType type{};
    gp_widget_get_type(widget, &type);

    if (type == GP_WIDGET_RADIO || type == GP_WIDGET_MENU) {
        const char* current = nullptr;
        if (gp_widget_get_value(widget, &current) == GP_OK && current) {
            outParam.currentValue = QString::fromUtf8(current);
        }
        const int choiceCount = gp_widget_count_choices(widget);
        for (int i = 0; i < choiceCount; ++i) {
            const char* choice = nullptr;
            if (gp_widget_get_choice(widget, i, &choice) == GP_OK && choice) {
                outParam.choices.append(QString::fromUtf8(choice));
            }
        }
    } else if (type == GP_WIDGET_TEXT) {
        const char* current = nullptr;
        if (gp_widget_get_value(widget, &current) == GP_OK && current) {
            outParam.currentValue = QString::fromUtf8(current);
        }
    } else if (type == GP_WIDGET_TOGGLE) {
        int val = 0;
        if (gp_widget_get_value(widget, &val) == GP_OK) {
            outParam.currentValue = val ? QStringLiteral("1") : QStringLiteral("0");
        }
    }

    return CameraResult::success();
}

CameraResult GPhoto2Backend::setParameter(const QString& key, const QString& value) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!camera_) {
        return CameraResult::failure(CameraErrorCode::DeviceNotFound, QStringLiteral("Camera is not connected."));
    }

    ScopedWidget root;
    int rc = gp_camera_get_config(camera_, &root.root, context_);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("read camera config"));
    }

    CameraWidget* widget = nullptr;
    const QByteArray keyUtf8 = key.toUtf8();
    rc = gp_widget_get_child_by_name(root.root, keyUtf8.constData(), &widget);
    if (rc < GP_OK || !widget) {
        return CameraResult::failure(
            CameraErrorCode::NotSupported,
            QStringLiteral("Parameter '%1' is not supported.").arg(key));
    }

    int readonlyFlag = 0;
    gp_widget_get_readonly(widget, &readonlyFlag);
    if (readonlyFlag != 0) {
        return CameraResult::failure(
            CameraErrorCode::NotSupported,
            QStringLiteral("Parameter '%1' is read-only in the current camera mode.").arg(key));
    }

    CameraWidgetType type{};
    gp_widget_get_type(widget, &type);

    if (type == GP_WIDGET_TOGGLE) {
        const int toggleVal = (value == QLatin1String("1") || value.compare(QLatin1String("true"), Qt::CaseInsensitive) == 0) ? 1 : 0;
        rc = gp_widget_set_value(widget, &toggleVal);
    } else {
        const QByteArray valUtf8 = value.toUtf8();
        rc = gp_widget_set_value(widget, valUtf8.constData());
    }
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("set %1").arg(key));
    }

    rc = gp_camera_set_config(camera_, root.root, context_);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("apply %1").arg(key));
    }

    return CameraResult::success();
}

CameraResult GPhoto2Backend::translateError(int gpError, const QString& operation) const {
    const QString gpText = QString::fromUtf8(gp_result_as_string(gpError));
    qCWarning(lcGPhoto2) << "libgphoto2 error during" << operation << ":" << gpError << gpText;

    switch (gpError) {
    case GP_ERROR_IO_USB_CLAIM:
        return CameraResult::failure(
            CameraErrorCode::UsbClaimFailed,
            QStringLiteral("Could not claim the USB camera during %1. Close other camera apps (on macOS, stop ptpcamerad) and try again.")
                .arg(operation));
    case GP_ERROR_CAMERA_BUSY:
        return CameraResult::failure(
            CameraErrorCode::Busy,
            QStringLiteral("Camera is busy during %1. Wait a moment and retry.").arg(operation));
    case GP_ERROR_MODEL_NOT_FOUND:
    case GP_ERROR_IO_INIT:
        return CameraResult::failure(
            CameraErrorCode::DeviceNotFound,
            QStringLiteral("Camera disconnected or unavailable during %1.").arg(operation));
    case GP_ERROR_NOT_SUPPORTED:
        return CameraResult::failure(
            CameraErrorCode::NotSupported,
            QStringLiteral("Operation '%1' is not supported by this camera.").arg(operation));
    default:
        return CameraResult::failure(
            CameraErrorCode::Unknown,
            QStringLiteral("Camera error while trying to %1 (%2).").arg(operation, gpText));
    }
}

void GPhoto2Backend::closeSessionLocked() {
    if (camera_) {
        gp_camera_exit(camera_, context_);
        gp_camera_unref(camera_);
        camera_ = nullptr;
        qCInfo(lcGPhoto2) << "Disconnected camera" << connectedDevice_.model;
        connectedDevice_ = {};
    }
}

} // namespace orc
