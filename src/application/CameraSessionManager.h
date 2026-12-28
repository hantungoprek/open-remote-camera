#pragma once

#include "camera/interfaces/CameraTypes.h"
#include "camera/interfaces/ICameraBackend.h"

#include <QImage>
#include <QList>
#include <QObject>
#include <QThread>

#include <atomic>
#include <memory>

namespace orc {

/**
 * @brief Application-layer coordinator for camera detection, session lifecycle,
 *        Live View streaming, parameter control, and shutter release.
 *
 * All ICameraBackend calls execute on a dedicated worker thread so the Qt UI
 * thread never blocks on USB I/O.
 */
class CameraSessionManager final : public QObject {
    Q_OBJECT

public:
    explicit CameraSessionManager(
        std::unique_ptr<ICameraBackend> backend,
        QObject* parent = nullptr);
    ~CameraSessionManager() override;

    CameraSessionManager(const CameraSessionManager&) = delete;
    CameraSessionManager& operator=(const CameraSessionManager&) = delete;

    ConnectionState state() const { return state_; }
    bool isLiveViewActive() const { return liveViewActive_; }
    bool isBusy() const { return busy_; }
    CameraDeviceInfo activeDevice() const { return activeDevice_; }
    QList<CameraDeviceInfo> detectedCameras() const { return detectedCameras_; }
    QString lastError() const { return lastError_; }

public slots:
    void detectCameras();
    void connectToCamera(const QString& port = QString());
    void disconnectCamera();

    void startLiveView();
    void stopLiveView();

    void refreshParameters();
    void setParameter(const QString& key, const QString& value);
    void triggerAutofocus();
    void triggerShutter(const QString& destinationDirectory = QString());
    void setCaptureDirectory(const QString& destinationDirectory);

signals:
    void stateChanged(orc::ConnectionState newState);
    void liveViewStateChanged(bool active);
    void busyStateChanged(bool busy);
    void camerasDetected(const QList<orc::CameraDeviceInfo>& cameras);
    void activeDeviceChanged(const orc::CameraDeviceInfo& device);
    void liveViewFrameReady(const QImage& frame);
    void parametersUpdated(const QList<orc::CameraParameter>& parameters);
    void transferProgressChanged(int percent, const QString& statusText);
    void imageCaptured(const orc::CaptureResult& capture);
    void captureSaved(const QString& savedPath, const QImage& thumbnail);
    void captureSaveFailed(const QString& errorMessage);
    void errorOccurred(const QString& message);
    void logMessage(const QString& entry);

private:
    void setState(ConnectionState newState);
    void setLiveViewActive(bool active);
    void setBusy(bool busy);
    void emitLog(const QString& level, const QString& text);
    void scheduleNextPreviewTick();
    void scheduleNextCapturePoll();
    QList<CameraParameter> readTrackedParametersLocked();

    std::unique_ptr<ICameraBackend> backend_;
    QThread workerThread_;
    QObject* worker_ = nullptr;

    std::atomic<bool> workerLiveViewRunning_{false};
    std::atomic<bool> workerCaptureMonitoring_{false};
    int consecutivePreviewErrors_ = 0;
    QString workerCaptureDirectory_;

    ConnectionState state_ = ConnectionState::Disconnected;
    bool liveViewActive_ = false;
    bool busy_ = false;
    CameraDeviceInfo activeDevice_;
    QList<CameraDeviceInfo> detectedCameras_;
    QString lastError_;
};

} // namespace orc
