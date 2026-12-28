#include "application/CameraSessionManager.h"
#include "camera/interfaces/ICameraBackend.h"

#include <QBuffer>
#include <QImage>
#include <QSignalSpy>
#include <QtTest>

#include <atomic>

namespace {

QByteArray makeTestJpeg(int w, int h) {
    QImage img(w, h, QImage::Format_RGB32);
    img.fill(Qt::darkGray);
    QByteArray bytes;
    QBuffer buf(&bytes);
    buf.open(QIODevice::WriteOnly);
    img.save(&buf, "JPEG");
    return bytes;
}

class MockPhase2Backend final : public orc::ICameraBackend {
public:
    bool connected = false;
    bool failPreviews = false;
    int previewCalls = 0;
    int captureCalls = 0;
    std::atomic<int> stopLiveViewCalls{0};
    QByteArray sampleJpeg = makeTestJpeg(160, 120);
    QString isoValue = QStringLiteral("400");

    QList<orc::CameraDeviceInfo> detectCameras(orc::CameraResult& outResult) override {
        outResult = orc::CameraResult::success();
        return {{QStringLiteral("Canon EOS 60D"), QStringLiteral("usb:020,015")}};
    }

    orc::CameraResult connectCamera(const QString&) override {
        connected = true;
        return orc::CameraResult::success();
    }

    void disconnectCamera() override {
        connected = false;
    }

    bool isConnected() const override { return connected; }

    orc::CameraDeviceInfo connectedDevice() const override {
        return connected
            ? orc::CameraDeviceInfo{QStringLiteral("Canon EOS 60D"), QStringLiteral("usb:020,015")}
            : orc::CameraDeviceInfo{};
    }

    orc::CameraResult capturePreviewFrame(QByteArray& outJpeg) override {
        ++previewCalls;
        if (failPreviews) {
            return orc::CameraResult::failure(
                orc::CameraErrorCode::DeviceNotFound,
                QStringLiteral("Camera disconnected during Live View"));
        }
        outJpeg = sampleJpeg;
        return orc::CameraResult::success();
    }

    orc::CameraResult captureImage(orc::CaptureResult& outCapture) override {
        ++captureCalls;
        outCapture.imageData = sampleJpeg;
        outCapture.suggestedFilename = QStringLiteral("IMG_0001.JPG");
        outCapture.mimeType = QStringLiteral("image/jpeg");
        return orc::CameraResult::success();
    }

    orc::CameraResult stopLiveView() override {
        ++stopLiveViewCalls;
        return orc::CameraResult::success();
    }

    orc::CameraResult getParameter(const QString& key, orc::CameraParameter& outParam) override {
        if (key == QLatin1String("iso")) {
            outParam = {key, QStringLiteral("ISO"), isoValue, {QStringLiteral("100"), QStringLiteral("400"), QStringLiteral("800")}, false, true};
            return orc::CameraResult::success();
        }
        if (key == QLatin1String("aperture")) {
            outParam = {key, QStringLiteral("Aperture"), QStringLiteral("implicit auto"), {}, true, true};
            return orc::CameraResult::success();
        }
        return orc::CameraResult::failure(orc::CameraErrorCode::NotSupported, QStringLiteral("Unsupported"));
    }

    orc::CameraResult setParameter(const QString& key, const QString& value) override {
        if (key == QLatin1String("iso")) {
            isoValue = value;
            return orc::CameraResult::success();
        }
        if (key == QLatin1String("aperture")) {
            return orc::CameraResult::failure(orc::CameraErrorCode::NotSupported, QStringLiteral("Aperture is read-only"));
        }
        return orc::CameraResult::failure(orc::CameraErrorCode::NotSupported, QStringLiteral("Unsupported"));
    }
};

} // namespace

class TestPhase2LiveView final : public QObject {
    Q_OBJECT

private slots:
    void liveViewStreamsFramesAndStopsCleanly() {
        auto backend = std::make_unique<MockPhase2Backend>();
        orc::CameraSessionManager manager(std::move(backend));

        manager.connectToCamera();
        QTRY_COMPARE_WITH_TIMEOUT(manager.state(), orc::ConnectionState::Connected, 1000);

        QSignalSpy frameSpy(&manager, &orc::CameraSessionManager::liveViewFrameReady);
        manager.startLiveView();
        QTRY_VERIFY_WITH_TIMEOUT(frameSpy.count() >= 2, 1000);
        QVERIFY(manager.isLiveViewActive());

        manager.stopLiveView();
        QVERIFY(!manager.isLiveViewActive());
    }

    void liveViewDisconnectsOnFatalPreviewError() {
        auto backend = std::make_unique<MockPhase2Backend>();
        auto* rawBackend = backend.get();
        orc::CameraSessionManager manager(std::move(backend));

        manager.connectToCamera();
        QTRY_COMPARE_WITH_TIMEOUT(manager.state(), orc::ConnectionState::Connected, 1000);

        rawBackend->failPreviews = true;
        manager.startLiveView();
        QTRY_COMPARE_WITH_TIMEOUT(manager.state(), orc::ConnectionState::Error, 1000);
        QVERIFY(!manager.isLiveViewActive());
    }

    void parameterSetAndShutterPauseResumeLiveView() {
        auto backend = std::make_unique<MockPhase2Backend>();
        orc::CameraSessionManager manager(std::move(backend));

        manager.connectToCamera();
        QTRY_COMPARE_WITH_TIMEOUT(manager.state(), orc::ConnectionState::Connected, 1000);

        QSignalSpy paramSpy(&manager, &orc::CameraSessionManager::parametersUpdated);
        manager.setParameter(QStringLiteral("iso"), QStringLiteral("800"));
        QVERIFY(paramSpy.wait(1000));

        const auto params = paramSpy.last().first().value<QList<orc::CameraParameter>>();
        bool foundIso800 = false;
        for (const auto& p : params) {
            if (p.key == QLatin1String("iso") && p.currentValue == QLatin1String("800")) {
                foundIso800 = true;
            }
        }
        QVERIFY(foundIso800);

        manager.startLiveView();
        QVERIFY(manager.isLiveViewActive());

        QSignalSpy captureSpy(&manager, &orc::CameraSessionManager::imageCaptured);
        manager.triggerShutter();
        QVERIFY(captureSpy.wait(1000));
        QTRY_VERIFY_WITH_TIMEOUT(manager.isLiveViewActive(), 1000);
    }

    void shutterCapturesWithLiveViewOff() {
        auto backend = std::make_unique<MockPhase2Backend>();
        auto* rawBackend = backend.get();
        orc::CameraSessionManager manager(std::move(backend));

        manager.connectToCamera();
        QTRY_COMPARE_WITH_TIMEOUT(manager.state(), orc::ConnectionState::Connected, 1000);
        manager.stopLiveView();

        QSignalSpy captureSpy(&manager, &orc::CameraSessionManager::imageCaptured);
        manager.triggerShutter();
        QVERIFY(captureSpy.wait(1000));
        QCOMPARE(rawBackend->captureCalls, 1);
        QVERIFY(!manager.isLiveViewActive());
    }

    void stoppingLiveViewStopsBackendAndClearsActiveState() {
        auto backend = std::make_unique<MockPhase2Backend>();
        auto* rawBackend = backend.get();
        orc::CameraSessionManager manager(std::move(backend));

        manager.connectToCamera();
        QTRY_COMPARE_WITH_TIMEOUT(manager.state(), orc::ConnectionState::Connected, 1000);
        manager.startLiveView();
        QVERIFY(manager.isLiveViewActive());

        manager.stopLiveView();
        QVERIFY(!manager.isLiveViewActive());
        QTRY_COMPARE_WITH_TIMEOUT(rawBackend->stopLiveViewCalls.load(), 1, 1000);
    }
};

QTEST_MAIN(TestPhase2LiveView)
#include "TestPhase2LiveView.moc"
