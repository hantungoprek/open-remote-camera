#include "application/CameraSessionManager.h"
#include "storage/StorageService.h"

#include <QDateTime>
#include <QLoggingCategory>
#include <QMetaObject>
#include <QTimer>

Q_LOGGING_CATEGORY(lcSession, "orc.session")

namespace orc {

namespace {

const QStringList& trackedParameterKeys() {
    static const QStringList keys = {
        QStringLiteral("autoexposuremode"),
        QStringLiteral("iso"),
        QStringLiteral("shutterspeed"),
        QStringLiteral("aperture"),
        QStringLiteral("whitebalance"),
        QStringLiteral("focusmode"),
        QStringLiteral("autofocusdrive")
    };
    return keys;
}

constexpr int kMaxConsecutivePreviewErrors = 3;
constexpr int kPreviewTickDelayMs = 16;

} // namespace

CameraSessionManager::CameraSessionManager(
    std::unique_ptr<ICameraBackend> backend,
    QObject* parent)
    : QObject(parent)
    , backend_(std::move(backend))
    , worker_(new QObject()) {
    qRegisterMetaType<ConnectionState>("orc::ConnectionState");
    qRegisterMetaType<CameraDeviceInfo>("orc::CameraDeviceInfo");
    qRegisterMetaType<CameraParameter>("orc::CameraParameter");
    qRegisterMetaType<CaptureResult>("orc::CaptureResult");
    qRegisterMetaType<CameraResult>("orc::CameraResult");
    qRegisterMetaType<QList<CameraDeviceInfo>>("QList<orc::CameraDeviceInfo>");
    qRegisterMetaType<QList<CameraParameter>>("QList<orc::CameraParameter>");

    worker_->moveToThread(&workerThread_);
    connect(&workerThread_, &QThread::finished, worker_, &QObject::deleteLater);
    workerThread_.start();
}

CameraSessionManager::~CameraSessionManager() {
    workerLiveViewRunning_.store(false);
    workerCaptureMonitoring_.store(false);
    if (workerThread_.isRunning()) {
        QMetaObject::invokeMethod(worker_, [this]() {
            if (backend_ && backend_->isConnected()) {
                backend_->disconnectCamera();
            }
        }, Qt::BlockingQueuedConnection);
        workerThread_.quit();
        workerThread_.wait();
    }
}

void CameraSessionManager::detectCameras() {
    emitLog(QStringLiteral("INFO"), QStringLiteral("Scanning USB for cameras..."));
    QMetaObject::invokeMethod(worker_, [this]() {
        CameraResult result;
        const QList<CameraDeviceInfo> cameras = backend_->detectCameras(result);

        QMetaObject::invokeMethod(this, [this, cameras, result]() {
            detectedCameras_ = cameras;
            emit camerasDetected(cameras);

            if (!result.ok) {
                lastError_ = result.message;
                emitLog(QStringLiteral("WARN"), result.message);
                emit errorOccurred(result.message);
                return;
            }

            if (cameras.isEmpty()) {
                emitLog(QStringLiteral("INFO"), QStringLiteral("No cameras detected."));
            } else {
                for (const auto& cam : cameras) {
                    emitLog(QStringLiteral("INFO"),
                            QStringLiteral("Detected %1 on %2").arg(cam.model, cam.port));
                }
            }
        }, Qt::QueuedConnection);
    }, Qt::QueuedConnection);
}

void CameraSessionManager::connectToCamera(const QString& port) {
    if (state_ == ConnectionState::Connecting) {
        return;
    }

    lastError_.clear();
    setState(ConnectionState::Connecting);
    emitLog(QStringLiteral("INFO"),
            port.isEmpty()
                ? QStringLiteral("Connecting to first available camera...")
                : QStringLiteral("Connecting to camera on %1...").arg(port));

    QMetaObject::invokeMethod(worker_, [this, port]() {
        const CameraResult result = backend_->connectCamera(port);
        const CameraDeviceInfo dev = backend_->connectedDevice();
        const QList<CameraParameter> params = result.ok ? readTrackedParametersLocked() : QList<CameraParameter>{};

        QMetaObject::invokeMethod(this, [this, result, dev, params]() {
            if (result.ok) {
                activeDevice_ = dev;
                lastError_.clear();
                emit activeDeviceChanged(dev);
                setState(ConnectionState::Connected);
                emit parametersUpdated(params);
                emitLog(QStringLiteral("INFO"),
                        QStringLiteral("Connected: %1 (%2)").arg(dev.model, dev.port));
                workerCaptureMonitoring_.store(true);
                QMetaObject::invokeMethod(worker_, [this]() {
                    scheduleNextCapturePoll();
                }, Qt::QueuedConnection);
            } else {
                activeDevice_ = {};
                lastError_ = result.message;
                emit activeDeviceChanged(activeDevice_);
                setState(ConnectionState::Error);
                emitLog(QStringLiteral("ERROR"), result.message);
                emit errorOccurred(result.message);
            }
        }, Qt::QueuedConnection);
    }, Qt::QueuedConnection);
}

void CameraSessionManager::disconnectCamera() {
    stopLiveView();
    workerCaptureMonitoring_.store(false);
    emitLog(QStringLiteral("INFO"), QStringLiteral("Disconnecting camera..."));
    QMetaObject::invokeMethod(worker_, [this]() {
        backend_->disconnectCamera();

        QMetaObject::invokeMethod(this, [this]() {
            activeDevice_ = {};
            lastError_.clear();
            emit activeDeviceChanged(activeDevice_);
            emit parametersUpdated({});
            setState(ConnectionState::Disconnected);
            emitLog(QStringLiteral("INFO"), QStringLiteral("Camera disconnected."));
        }, Qt::QueuedConnection);
    }, Qt::QueuedConnection);
}

void CameraSessionManager::startLiveView() {
    if (state_ != ConnectionState::Connected || liveViewActive_) {
        return;
    }

    consecutivePreviewErrors_ = 0;
    workerLiveViewRunning_.store(true);
    setLiveViewActive(true);
    emitLog(QStringLiteral("INFO"), QStringLiteral("Live View started."));

    QMetaObject::invokeMethod(worker_, [this]() {
        scheduleNextPreviewTick();
    }, Qt::QueuedConnection);
}

void CameraSessionManager::stopLiveView() {
    if (!liveViewActive_ && !workerLiveViewRunning_.load()) {
        return;
    }

    workerLiveViewRunning_.store(false);
    setLiveViewActive(false);
    QMetaObject::invokeMethod(worker_, [this]() {
        const CameraResult result = backend_->stopLiveView();
        QMetaObject::invokeMethod(this, [this, result]() {
            if (result.ok) {
                emitLog(QStringLiteral("INFO"), QStringLiteral("Live View stopped on camera."));
            } else {
                emitLog(QStringLiteral("WARN"),
                        QStringLiteral("App preview stopped, but camera Live View may still be active: %1")
                            .arg(result.message));
                emit errorOccurred(result.message);
            }
        }, Qt::QueuedConnection);
    }, Qt::QueuedConnection);
}

void CameraSessionManager::scheduleNextPreviewTick() {
    if (!workerLiveViewRunning_.load()) {
        return;
    }

    QByteArray jpeg;
    const CameraResult res = backend_->capturePreviewFrame(jpeg);
    if (!workerLiveViewRunning_.load()) {
        return;
    }

    if (res.ok) {
        QImage frame;
        if (frame.loadFromData(jpeg, "JPEG")) {
            consecutivePreviewErrors_ = 0;
            QMetaObject::invokeMethod(this, [this, frame]() {
                if (liveViewActive_) {
                    emit liveViewFrameReady(frame);
                }
            }, Qt::QueuedConnection);
        }
    } else {
        ++consecutivePreviewErrors_;
        const bool fatalDisconnect = (res.errorCode == CameraErrorCode::DeviceNotFound) ||
                                     (consecutivePreviewErrors_ >= kMaxConsecutivePreviewErrors);
        if (fatalDisconnect) {
            workerLiveViewRunning_.store(false);
            const QString msg = res.message;
            QMetaObject::invokeMethod(this, [this, msg]() {
                setLiveViewActive(false);
                lastError_ = msg;
                activeDevice_ = {};
                emit activeDeviceChanged(activeDevice_);
                setState(ConnectionState::Error);
                emitLog(QStringLiteral("ERROR"), msg);
                emit errorOccurred(msg);
            }, Qt::QueuedConnection);
            return;
        }
    }

    QTimer::singleShot(kPreviewTickDelayMs, worker_, [this]() {
        scheduleNextPreviewTick();
    });
}

void CameraSessionManager::scheduleNextCapturePoll() {
    if (!workerCaptureMonitoring_.load()) {
        return;
    }

    CaptureResult capture;
    bool captureAvailable = false;
    const CameraResult result = backend_->pollCapturedImage(capture, captureAvailable);
    if (captureAvailable) {
        const QString destinationDirectory = workerCaptureDirectory_;
        QMetaObject::invokeMethod(this, [this]() {
            setBusy(true);
            emit transferProgressChanged(10, QStringLiteral("Camera shutter detected; downloading..."));
        }, Qt::QueuedConnection);

        if (!result.ok) {
            QMetaObject::invokeMethod(this, [this, result]() {
                setBusy(false);
                emit transferProgressChanged(
                    0, QStringLiteral("Transfer failed: %1").arg(result.message));
                emitLog(QStringLiteral("ERROR"), result.message);
                emit errorOccurred(result.message);
            }, Qt::QueuedConnection);
        } else {
            StorageSaveResult saveResult;
            QImage thumbnail;
            if (!destinationDirectory.isEmpty()) {
                StorageService storage;
                saveResult = storage.saveCapture(
                    capture.imageData, destinationDirectory, capture.suggestedFilename);
                if (saveResult.ok) {
                    QImage decoded;
                    if (decoded.loadFromData(capture.imageData)) {
                        thumbnail = decoded.scaled(
                            160, 108, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                    }
                }
            }

            QMetaObject::invokeMethod(
                this,
                [this, capture, saveResult, thumbnail, destinationDirectory]() {
                    setBusy(false);
                    emitLog(QStringLiteral("INFO"),
                            QStringLiteral("Physical shutter captured %1 (%2 bytes)")
                                .arg(capture.suggestedFilename)
                                .arg(capture.imageData.size()));
                    emit imageCaptured(capture);

                    if (destinationDirectory.isEmpty()) {
                        emit transferProgressChanged(100, QStringLiteral("Captured"));
                    } else if (saveResult.ok) {
                        emit transferProgressChanged(100, QStringLiteral("Saved"));
                        emitLog(QStringLiteral("INFO"),
                                QStringLiteral("Saved %1").arg(saveResult.savedPath));
                        emit captureSaved(saveResult.savedPath, thumbnail);
                    } else {
                        emit transferProgressChanged(0, QStringLiteral("Save failed"));
                        emitLog(QStringLiteral("ERROR"), saveResult.errorMessage);
                        emit captureSaveFailed(saveResult.errorMessage);
                    }
                },
                Qt::QueuedConnection);
        }
    } else if (!result.ok && result.errorCode == CameraErrorCode::DeviceNotFound) {
        workerCaptureMonitoring_.store(false);
        QMetaObject::invokeMethod(this, [this, result]() {
            lastError_ = result.message;
            activeDevice_ = {};
            emit activeDeviceChanged(activeDevice_);
            setState(ConnectionState::Error);
            emitLog(QStringLiteral("ERROR"), result.message);
            emit errorOccurred(result.message);
        }, Qt::QueuedConnection);
        return;
    }

    QTimer::singleShot(50, worker_, [this]() {
        scheduleNextCapturePoll();
    });
}

void CameraSessionManager::setCaptureDirectory(const QString& destinationDirectory) {
    QMetaObject::invokeMethod(worker_, [this, destinationDirectory]() {
        workerCaptureDirectory_ = destinationDirectory;
    }, Qt::QueuedConnection);
}

void CameraSessionManager::refreshParameters() {
    if (state_ != ConnectionState::Connected) {
        return;
    }

    QMetaObject::invokeMethod(worker_, [this]() {
        const QList<CameraParameter> params = readTrackedParametersLocked();
        QMetaObject::invokeMethod(this, [this, params]() {
            emit parametersUpdated(params);
        }, Qt::QueuedConnection);
    }, Qt::QueuedConnection);
}

void CameraSessionManager::setParameter(const QString& key, const QString& value) {
    if (state_ != ConnectionState::Connected) {
        return;
    }

    emitLog(QStringLiteral("INFO"), QStringLiteral("Setting %1 = %2").arg(key, value));
    QMetaObject::invokeMethod(worker_, [this, key, value]() {
        const CameraResult res = backend_->setParameter(key, value);
        const QList<CameraParameter> params = readTrackedParametersLocked();

        QMetaObject::invokeMethod(this, [this, key, res, params]() {
            emit parametersUpdated(params);
            if (!res.ok) {
                emitLog(QStringLiteral("WARN"), res.message);
                emit errorOccurred(res.message);
            }
        }, Qt::QueuedConnection);
    }, Qt::QueuedConnection);
}

void CameraSessionManager::triggerAutofocus() {
    if (state_ != ConnectionState::Connected || busy_) {
        return;
    }

    setBusy(true);
    emitLog(QStringLiteral("INFO"), QStringLiteral("Triggering autofocus..."));
    QMetaObject::invokeMethod(worker_, [this]() {
        const CameraResult res = backend_->setParameter(QStringLiteral("autofocusdrive"), QStringLiteral("1"));
        QMetaObject::invokeMethod(this, [this, res]() {
            setBusy(false);
            if (!res.ok) {
                emitLog(QStringLiteral("WARN"), res.message);
                emit errorOccurred(res.message);
            } else {
                emitLog(QStringLiteral("INFO"), QStringLiteral("Autofocus completed."));
            }
        }, Qt::QueuedConnection);
    }, Qt::QueuedConnection);
}

void CameraSessionManager::triggerShutter(const QString& destinationDirectory) {
    if (state_ != ConnectionState::Connected || busy_) {
        return;
    }
    setCaptureDirectory(destinationDirectory);

    const bool wasLiveView = liveViewActive_;
    // Cancel any queued/in-flight preview tick before scheduling the still
    // capture. Keep this unconditional: the UI state can already be off while
    // a preview callback is still queued on the camera worker thread.
    workerLiveViewRunning_.store(false);
    if (wasLiveView) {
        setLiveViewActive(false);
    }

    setBusy(true);
    emit transferProgressChanged(10, QStringLiteral("Triggering shutter..."));
    emitLog(QStringLiteral("INFO"), QStringLiteral("Triggering shutter release..."));

    QMetaObject::invokeMethod(worker_, [this, wasLiveView, destinationDirectory]() {
        CaptureResult capture;
        const CameraResult res = backend_->captureImage(capture);

        if (!res.ok) {
            QMetaObject::invokeMethod(this, [this, res, wasLiveView]() {
                setBusy(false);
                emit transferProgressChanged(0, QStringLiteral("Transfer failed: %1").arg(res.message));
                emitLog(QStringLiteral("ERROR"), res.message);
                emit errorOccurred(res.message);
                if (res.errorCode == CameraErrorCode::DeviceNotFound) {
                    activeDevice_ = {};
                    emit activeDeviceChanged(activeDevice_);
                    setState(ConnectionState::Error);
                } else if (wasLiveView && state_ == ConnectionState::Connected) {
                    startLiveView();
                }
            }, Qt::QueuedConnection);
            return;
        }

        QMetaObject::invokeMethod(this, [this]() {
            emit transferProgressChanged(65, QStringLiteral("Saving to disk..."));
        }, Qt::QueuedConnection);

        StorageSaveResult saveRes;
        QImage thumb;
        if (!destinationDirectory.isEmpty()) {
            StorageService storage;
            saveRes = storage.saveCapture(capture.imageData, destinationDirectory, capture.suggestedFilename);
            if (saveRes.ok) {
                QImage decoded;
                if (decoded.loadFromData(capture.imageData)) {
                    thumb = decoded.scaled(160, 108, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                }
            }
        }

        QMetaObject::invokeMethod(this, [this, capture, saveRes, thumb, destinationDirectory, wasLiveView]() {
            setBusy(false);
            emitLog(QStringLiteral("INFO"),
                    QStringLiteral("Captured %1 (%2 bytes)")
                        .arg(capture.suggestedFilename)
                        .arg(capture.imageData.size()));
            emit imageCaptured(capture);

            if (!destinationDirectory.isEmpty()) {
                if (saveRes.ok) {
                    emit transferProgressChanged(100, QStringLiteral("Saved"));
                    emitLog(QStringLiteral("INFO"), QStringLiteral("Saved %1").arg(saveRes.savedPath));
                    emit captureSaved(saveRes.savedPath, thumb);
                } else {
                    emit transferProgressChanged(0, QStringLiteral("Save failed"));
                    emitLog(QStringLiteral("ERROR"), saveRes.errorMessage);
                    emit captureSaveFailed(saveRes.errorMessage);
                }
            } else {
                emit transferProgressChanged(100, QStringLiteral("Captured"));
            }

            if (wasLiveView && state_ == ConnectionState::Connected) {
                startLiveView();
            }
        }, Qt::QueuedConnection);
    }, Qt::QueuedConnection);
}

QList<CameraParameter> CameraSessionManager::readTrackedParametersLocked() {
    QList<CameraParameter> list;
    for (const QString& key : trackedParameterKeys()) {
        CameraParameter param;
        const CameraResult res = backend_->getParameter(key, param);
        if (!res.ok && !param.supported) {
            param = {key, key, {}, {}, true, false};
        }
        list.append(param);
    }
    return list;
}

void CameraSessionManager::setState(ConnectionState newState) {
    if (state_ != newState) {
        state_ = newState;
        emit stateChanged(newState);
    }
}

void CameraSessionManager::setLiveViewActive(bool active) {
    if (liveViewActive_ != active) {
        liveViewActive_ = active;
        emit liveViewStateChanged(active);
    }
}

void CameraSessionManager::setBusy(bool busy) {
    if (busy_ != busy) {
        busy_ = busy;
        emit busyStateChanged(busy);
    }
}

void CameraSessionManager::emitLog(const QString& level, const QString& text) {
    const QString ts = QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss"));
    const QString line = QStringLiteral("[%1] [%2] %3").arg(ts, level, text);
    if (level == QLatin1String("ERROR") || level == QLatin1String("WARN")) {
        qCWarning(lcSession) << text;
    } else {
        qCInfo(lcSession) << text;
    }
    emit logMessage(line);
}

} // namespace orc
