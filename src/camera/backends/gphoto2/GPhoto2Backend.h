#pragma once

#include "camera/interfaces/ICameraBackend.h"

#include <mutex>

struct _Camera;
typedef struct _Camera Camera;
struct _GPContext;
typedef struct _GPContext GPContext;

namespace orc {

/**
 * @brief libgphoto2 camera backend implementation.
 *
 * All public methods serialize access to libgphoto2 via mutex because
 * libgphoto2 camera sessions are not thread-safe for concurrent calls.
 */
class GPhoto2Backend final : public ICameraBackend {
public:
    GPhoto2Backend();
    ~GPhoto2Backend() override;

    GPhoto2Backend(const GPhoto2Backend&) = delete;
    GPhoto2Backend& operator=(const GPhoto2Backend&) = delete;

    QList<CameraDeviceInfo> detectCameras(CameraResult& outResult) override;
    CameraResult connectCamera(const QString& port) override;
    void disconnectCamera() override;
    bool isConnected() const override;
    CameraDeviceInfo connectedDevice() const override;

    CameraResult capturePreviewFrame(QByteArray& outJpeg) override;
    CameraResult captureImage(CaptureResult& outCapture) override;
    CameraResult stopLiveView() override;
    CameraResult pollCapturedImage(CaptureResult& outCapture, bool& captureAvailable) override;

    CameraResult getParameter(const QString& key, CameraParameter& outParam) override;
    CameraResult setParameter(const QString& key, const QString& value) override;

private:
    int openAndInitLocked(const QString& targetModel, const QString& targetPort);
    CameraResult translateError(int gpError, const QString& operation) const;
    CameraResult downloadImageLocked(const QString& folder, const QString& name, CaptureResult& outCapture);
    void closeSessionLocked();

    mutable std::mutex mutex_;
    GPContext* context_ = nullptr;
    Camera* camera_ = nullptr;
    CameraDeviceInfo connectedDevice_;
    QStringList recentlyDownloadedPaths_;
};

} // namespace orc
