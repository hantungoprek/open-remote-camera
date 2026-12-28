#include "camera/backends/gphoto2/GPhoto2Backend.h"

#include <gphoto2/gphoto2.h>

#include <QLoggingCategory>
#include <QProcess>
#include <QThread>
#include <QFileInfo>

#include <cstdlib>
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

bool findNewestImage(
    Camera* camera,
    GPContext* context,
    const QString& folder,
    CameraFilePath& newestPath,
    qint64& newestMtime,
    int depth = 0) {
    if (depth > 8) {
        return false;
    }

    bool found = false;
    ScopedCameraList files;
    if (gp_list_new(&files.list) >= GP_OK &&
        gp_camera_folder_list_files(camera, folder.toUtf8().constData(), files.list, context) >= GP_OK) {
        const int count = gp_list_count(files.list);
        for (int i = 0; i < count; ++i) {
            const char* name = nullptr;
            if (gp_list_get_name(files.list, i, &name) < GP_OK || !name) {
                continue;
            }

            CameraFileInfo info{};
            const int infoRc = gp_camera_file_get_info(camera, folder.toUtf8().constData(), name, &info, context);
            const QString mime = infoRc >= GP_OK ? QString::fromUtf8(info.file.type) : QString();
            const QString suffix = QFileInfo(QString::fromUtf8(name)).suffix().toLower();
            const bool image = mime.startsWith(QStringLiteral("image/")) ||
                suffix == QLatin1String("jpg") || suffix == QLatin1String("jpeg") ||
                suffix == QLatin1String("png") || suffix == QLatin1String("raw") ||
                suffix == QLatin1String("cr2") || suffix == QLatin1String("cr3") ||
                suffix == QLatin1String("nef") || suffix == QLatin1String("arw");
            if (!image) {
                continue;
            }

            const qint64 mtime = infoRc >= GP_OK && (info.file.fields & GP_FILE_INFO_MTIME)
                ? static_cast<qint64>(info.file.mtime)
                : 0;
            if (!found || mtime > newestMtime || (mtime == newestMtime && QString::fromUtf8(name) > QString::fromUtf8(newestPath.name))) {
                qstrncpy(newestPath.folder, folder.toUtf8().constData(), sizeof(newestPath.folder));
                qstrncpy(newestPath.name, name, sizeof(newestPath.name));
                newestMtime = mtime;
                found = true;
            }
        }
    }

    ScopedCameraList folders;
    if (gp_list_new(&folders.list) >= GP_OK &&
        gp_camera_folder_list_folders(camera, folder.toUtf8().constData(), folders.list, context) >= GP_OK) {
        const int count = gp_list_count(folders.list);
        for (int i = 0; i < count; ++i) {
            const char* name = nullptr;
            if (gp_list_get_name(folders.list, i, &name) < GP_OK || !name) {
                continue;
            }
            const QString child = folder == QLatin1String("/")
                ? QStringLiteral("/%1").arg(QString::fromUtf8(name))
                : QStringLiteral("%1/%2").arg(folder, QString::fromUtf8(name));
            found = findNewestImage(camera, context, child, newestPath, newestMtime, depth + 1) || found;
        }
    }
    return found;
}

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

CameraResult GPhoto2Backend::stopLiveView() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!camera_) {
        return CameraResult::success();
    }

    ScopedWidget config;
    int rc = gp_camera_get_config(camera_, &config.root, context_);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("read Live View configuration"));
    }

    CameraWidget* viewfinder = nullptr;
    const QByteArray key = QByteArrayLiteral("viewfinder");
    if (gp_widget_get_child_by_name(config.root, key.constData(), &viewfinder) < GP_OK || !viewfinder) {
        return CameraResult::failure(
            CameraErrorCode::NotSupported,
            QStringLiteral("The camera does not expose a remote viewfinder stop control."));
    }

    CameraWidgetType type{};
    if (gp_widget_get_type(viewfinder, &type) < GP_OK || type != GP_WIDGET_TOGGLE) {
        return CameraResult::failure(
            CameraErrorCode::NotSupported,
            QStringLiteral("The camera's remote viewfinder control is not a toggle."));
    }

    int disabled = 0;
    rc = gp_widget_set_value(viewfinder, &disabled);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("disable camera Live View"));
    }
    rc = gp_camera_set_config(camera_, config.root, context_);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("disable camera Live View"));
    }
    return CameraResult::success();
}

CameraResult GPhoto2Backend::downloadImageLocked(
    const QString& folder,
    const QString& name,
    CaptureResult& outCapture) {
    ScopedCameraFile file;
    int rc = gp_file_new(&file.file);
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("allocate download buffer"));
    }

    const QByteArray folderUtf8 = folder.toUtf8();
    const QByteArray nameUtf8 = name.toUtf8();
    constexpr int kDownloadAttempts = 12;
    for (int attempt = 0; attempt < kDownloadAttempts; ++attempt) {
        gp_file_clean(file.file);
        rc = gp_camera_file_get(
            camera_, folderUtf8.constData(), nameUtf8.constData(), GP_FILE_TYPE_NORMAL, file.file, context_);
        if (rc >= GP_OK || (rc != GP_ERROR_FILE_NOT_FOUND && rc != GP_ERROR_CAMERA_BUSY) ||
            attempt + 1 == kDownloadAttempts) {
            break;
        }
        QThread::msleep(250);
    }
    if (rc < GP_OK) {
        return translateError(rc, QStringLiteral("download captured photo"));
    }

    const char* data = nullptr;
    unsigned long size = 0;
    rc = gp_file_get_data_and_size(file.file, &data, &size);
    if (rc < GP_OK || !data || size == 0) {
        return CameraResult::failure(
            CameraErrorCode::TransferFailed, QStringLiteral("Downloaded photo data is empty."));
    }

    outCapture.imageData = QByteArray(data, static_cast<qsizetype>(size));
    outCapture.suggestedFilename = name;
    const char* mime = nullptr;
    if (gp_file_get_mime_type(file.file, &mime) == GP_OK && mime) {
        outCapture.mimeType = QString::fromUtf8(mime);
    }

    if (folder == QLatin1String("/") && name.startsWith(QLatin1String("capt"))) {
        gp_camera_file_delete(camera_, folderUtf8.constData(), nameUtf8.constData(), context_);
    }

    return CameraResult::success();
}

CameraResult GPhoto2Backend::pollCapturedImage(CaptureResult& outCapture, bool& captureAvailable) {
    std::lock_guard<std::mutex> lock(mutex_);
    captureAvailable = false;
    if (!camera_) {
        return CameraResult::failure(CameraErrorCode::DeviceNotFound, QStringLiteral("Camera is not connected."));
    }

    CameraEventType eventType = GP_EVENT_UNKNOWN;
    void* eventData = nullptr;
    const int rc = gp_camera_wait_for_event(camera_, 200, &eventType, &eventData, context_);
    if (rc < GP_OK) {
        if (eventData) {
            std::free(eventData);
        }
        if (rc == GP_ERROR_CAMERA_BUSY) {
            return CameraResult::success();
        }
        return translateError(rc, QStringLiteral("wait for camera capture"));
    }

    if (eventType != GP_EVENT_FILE_ADDED || !eventData) {
        if (eventData) {
            std::free(eventData);
        }
        return CameraResult::success();
    }

    const auto* addedPath = static_cast<const CameraFilePath*>(eventData);
    const QString folder = QString::fromUtf8(addedPath->folder);
    const QString name = QString::fromUtf8(addedPath->name);
    std::free(eventData);

    const QString pathKey = folder + QLatin1Char('/') + name;
    if (recentlyDownloadedPaths_.contains(pathKey)) {
        return CameraResult::success();
    }

    captureAvailable = true;
    const CameraResult result = downloadImageLocked(folder, name, outCapture);
    if (result.ok) {
        recentlyDownloadedPaths_.append(pathKey);
        if (recentlyDownloadedPaths_.size() > 64) {
            recentlyDownloadedPaths_.removeFirst();
        }
    }
    return result;
}

CameraResult GPhoto2Backend::captureImage(CaptureResult& outCapture) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!camera_) {
        return CameraResult::failure(CameraErrorCode::DeviceNotFound, QStringLiteral("Camera is not connected."));
    }

    // Some cameras expose reliable tethered capture/download only when the
    // capture target is their internal RAM. Use it for this transaction, then
    // put the user's original target back after the transfer.
    QString previousCaptureTarget;
    bool restoreCaptureTarget = false;
    {
        ScopedWidget config;
        int configRc = gp_camera_get_config(camera_, &config.root, context_);
        if (configRc >= GP_OK) {
            CameraWidget* targetWidget = nullptr;
            if (gp_widget_get_child_by_name(config.root, "capturetarget", &targetWidget) >= GP_OK && targetWidget) {
                const char* current = nullptr;
                if (gp_widget_get_value(targetWidget, &current) >= GP_OK && current) {
                    previousCaptureTarget = QString::fromUtf8(current);
                    int choiceCount = gp_widget_count_choices(targetWidget);
                    bool hasInternalRam = false;
                    for (int i = 0; i < choiceCount; ++i) {
                        const char* choice = nullptr;
                        if (gp_widget_get_choice(targetWidget, i, &choice) >= GP_OK && choice &&
                            QString::fromUtf8(choice).compare(QStringLiteral("Internal RAM"), Qt::CaseInsensitive) == 0) {
                            hasInternalRam = true;
                            break;
                        }
                    }
                    if (hasInternalRam && previousCaptureTarget.compare(QStringLiteral("Internal RAM"), Qt::CaseInsensitive) != 0) {
                        const QByteArray ram = QByteArrayLiteral("Internal RAM");
                        configRc = gp_widget_set_value(targetWidget, ram.constData());
                        if (configRc >= GP_OK) {
                            configRc = gp_camera_set_config(camera_, config.root, context_);
                        }
                        if (configRc < GP_OK) {
                            return translateError(configRc, QStringLiteral("select Internal RAM for tethered capture"));
                        }
                        restoreCaptureTarget = true;
                    }
                }
            }
        }
    }

    const auto restoreTarget = [this, &restoreCaptureTarget, &previousCaptureTarget]() {
        if (!restoreCaptureTarget) {
            return;
        }
        ScopedWidget config;
        if (gp_camera_get_config(camera_, &config.root, context_) < GP_OK) {
            qCWarning(lcGPhoto2) << "Could not read camera config to restore capturetarget";
            return;
        }
        CameraWidget* targetWidget = nullptr;
        const QByteArray key = QByteArrayLiteral("capturetarget");
        if (gp_widget_get_child_by_name(config.root, key.constData(), &targetWidget) < GP_OK || !targetWidget) {
            qCWarning(lcGPhoto2) << "Could not find capturetarget to restore";
            return;
        }
        const QByteArray previous = previousCaptureTarget.toUtf8();
        if (gp_widget_set_value(targetWidget, previous.constData()) < GP_OK ||
            gp_camera_set_config(camera_, config.root, context_) < GP_OK) {
            qCWarning(lcGPhoto2) << "Could not restore capturetarget" << previousCaptureTarget;
            return;
        }
        restoreCaptureTarget = false;
    };

    CameraFilePath path{};
    int rc = gp_camera_capture(camera_, GP_CAPTURE_IMAGE, &path, context_);
    if (rc < GP_OK) {
        if (rc == GP_ERROR_CAMERA_BUSY) {
            qCInfo(lcGPhoto2) << "Camera is busy; looking for the latest already-captured image to download";
            // A physical shutter press is reported by libgphoto2 as a
            // FILE_ADDED event. Drain those events first: folder scans can be
            // stale while the camera is still finishing the write.
            for (int attempt = 0; attempt < 12; ++attempt) {
                CameraEventType eventType = GP_EVENT_UNKNOWN;
                void* eventData = nullptr;
                const int eventRc = gp_camera_wait_for_event(camera_, 250, &eventType, &eventData, context_);
                if (eventRc < GP_OK) {
                    if (eventData) {
                        std::free(eventData);
                    }
                    if (eventRc == GP_ERROR_CAMERA_BUSY) {
                        QThread::msleep(250);
                        continue;
                    }
                    break;
                }
                if (eventType == GP_EVENT_FILE_ADDED && eventData) {
                    const auto* addedPath = static_cast<const CameraFilePath*>(eventData);
                    path = *addedPath;
                    std::free(eventData);
                    rc = GP_OK;
                    break;
                }
                if (eventData) {
                    std::free(eventData);
                }
                if (eventType == GP_EVENT_TIMEOUT) {
                    continue;
                }
            }

            // Some drivers do not emit FILE_ADDED for a hardware shutter.
            // Fall back to locating the newest image on the camera.
            if (rc < GP_OK) {
                for (int attempt = 0; attempt < 12; ++attempt) {
                    qint64 newestMtime = -1;
                    if (findNewestImage(camera_, context_, QStringLiteral("/"), path, newestMtime)) {
                        rc = GP_OK;
                        break;
                    }
                    if (attempt + 1 < 12) {
                        QThread::msleep(250);
                    }
                }
            }
        }
    }
    if (rc < GP_OK) {
        restoreTarget();
        return translateError(rc, QStringLiteral("trigger shutter"));
    }

    const QString folder = QString::fromUtf8(path.folder);
    const QString name = QString::fromUtf8(path.name);
    const CameraResult downloadResult = downloadImageLocked(folder, name, outCapture);
    if (!downloadResult.ok) {
        restoreTarget();
        return downloadResult;
    }

    const QString pathKey = folder + QLatin1Char('/') + name;
    recentlyDownloadedPaths_.append(pathKey);
    if (recentlyDownloadedPaths_.size() > 64) {
        recentlyDownloadedPaths_.removeFirst();
    }

    restoreTarget();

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
    recentlyDownloadedPaths_.clear();
    if (camera_) {
        gp_camera_exit(camera_, context_);
        gp_camera_unref(camera_);
        camera_ = nullptr;
        qCInfo(lcGPhoto2) << "Disconnected camera" << connectedDevice_.model;
        connectedDevice_ = {};
    }
}

} // namespace orc
