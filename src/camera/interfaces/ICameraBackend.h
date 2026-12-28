#pragma once

#include "camera/interfaces/CameraTypes.h"

#include <QList>
#include <QString>

namespace orc {

/**
 * @brief Abstract camera backend interface.
 *
 * UI and Application layers communicate exclusively through this contract
 * so hardware backends (libgphoto2, platform adapters, mocks) remain swappable.
 */
class ICameraBackend {
public:
    virtual ~ICameraBackend() = default;

    virtual QList<CameraDeviceInfo> detectCameras(CameraResult& outResult) = 0;
    virtual CameraResult connectCamera(const QString& port) = 0;
    virtual void disconnectCamera() = 0;
    virtual bool isConnected() const = 0;
    virtual CameraDeviceInfo connectedDevice() const = 0;

    virtual CameraResult capturePreviewFrame(QByteArray& outJpeg) = 0;
    virtual CameraResult captureImage(CaptureResult& outCapture) = 0;
    virtual CameraResult stopLiveView() {
        return CameraResult::failure(
            CameraErrorCode::NotSupported,
            QStringLiteral("This camera backend cannot stop Live View on the camera."));
    }
    virtual CameraResult pollCapturedImage(CaptureResult& outCapture, bool& captureAvailable) {
        Q_UNUSED(outCapture);
        captureAvailable = false;
        return CameraResult::success();
    }

    virtual CameraResult getParameter(const QString& key, CameraParameter& outParam) = 0;
    virtual CameraResult setParameter(const QString& key, const QString& value) = 0;
};

} // namespace orc
