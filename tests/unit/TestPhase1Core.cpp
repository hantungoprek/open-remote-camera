#include "application/CameraSessionManager.h"
#include "camera/interfaces/ICameraBackend.h"
#include "storage/StorageService.h"

#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest>

namespace {

class MockCameraBackend final : public orc::ICameraBackend {
public:
    QList<orc::CameraDeviceInfo> devicesToReturn;
    orc::CameraResult detectResult = orc::CameraResult::success();
    orc::CameraResult connectResult = orc::CameraResult::success();
    bool connected = false;
    orc::CameraDeviceInfo currentDevice;

    QList<orc::CameraDeviceInfo> detectCameras(orc::CameraResult& outResult) override {
        outResult = detectResult;
        return devicesToReturn;
    }

    orc::CameraResult connectCamera(const QString& port) override {
        if (!connectResult.ok) {
            return connectResult;
        }
        connected = true;
        currentDevice = devicesToReturn.isEmpty()
            ? orc::CameraDeviceInfo{QStringLiteral("Mock EOS 60D"), port.isEmpty() ? QStringLiteral("usb:001,002") : port}
            : devicesToReturn.first();
        return orc::CameraResult::success();
    }

    void disconnectCamera() override {
        connected = false;
        currentDevice = {};
    }

    bool isConnected() const override { return connected; }
    orc::CameraDeviceInfo connectedDevice() const override { return currentDevice; }

    orc::CameraResult capturePreviewFrame(QByteArray&) override {
        return orc::CameraResult::failure(orc::CameraErrorCode::NotSupported, QStringLiteral("Not used in Phase 1"));
    }

    orc::CameraResult captureImage(orc::CaptureResult&) override {
        return orc::CameraResult::failure(orc::CameraErrorCode::NotSupported, QStringLiteral("Not used in Phase 1"));
    }

    orc::CameraResult getParameter(const QString&, orc::CameraParameter&) override {
        return orc::CameraResult::failure(orc::CameraErrorCode::NotSupported, QStringLiteral("Not used in Phase 1"));
    }

    orc::CameraResult setParameter(const QString&, const QString&) override {
        return orc::CameraResult::failure(orc::CameraErrorCode::NotSupported, QStringLiteral("Not used in Phase 1"));
    }
};

} // namespace

class TestPhase1Core final : public QObject {
    Q_OBJECT

private slots:
    void storagePreventsOverwriteAndValidatesInput() {
        QTemporaryDir tempDir;
        QVERIFY(tempDir.isValid());

        orc::StorageService storage;
        const QByteArray payload1("JPEG_DATA_1");
        const QByteArray payload2("JPEG_DATA_2");

        const auto res1 = storage.saveCapture(payload1, tempDir.path(), QStringLiteral("IMG_0001.JPG"));
        QVERIFY(res1.ok);
        QVERIFY(res1.savedPath.endsWith(QStringLiteral("IMG_0001.JPG")));

        const auto res2 = storage.saveCapture(payload2, tempDir.path(), QStringLiteral("IMG_0001.JPG"));
        QVERIFY(res2.ok);
        QVERIFY(res2.savedPath != res1.savedPath);
        QVERIFY(res2.savedPath.endsWith(QStringLiteral("IMG_0001_1.JPG")));

        const auto emptyRes = storage.saveCapture(QByteArray(), tempDir.path(), QStringLiteral("empty.jpg"));
        QVERIFY(!emptyRes.ok);
    }

    void sessionManagerDetectsConnectsAndDisconnects() {
        auto backend = std::make_unique<MockCameraBackend>();
        backend->devicesToReturn = {{QStringLiteral("Canon EOS 60D"), QStringLiteral("usb:020,015")}};

        orc::CameraSessionManager manager(std::move(backend));
        QSignalSpy detectSpy(&manager, &orc::CameraSessionManager::camerasDetected);
        QSignalSpy stateSpy(&manager, &orc::CameraSessionManager::stateChanged);

        manager.detectCameras();
        QVERIFY(detectSpy.wait(1000));
        QCOMPARE(manager.detectedCameras().size(), 1);
        QCOMPARE(manager.detectedCameras().first().model, QStringLiteral("Canon EOS 60D"));

        manager.connectToCamera(QStringLiteral("usb:020,015"));
        QTRY_COMPARE_WITH_TIMEOUT(manager.state(), orc::ConnectionState::Connected, 1000);
        QCOMPARE(manager.activeDevice().model, QStringLiteral("Canon EOS 60D"));

        manager.disconnectCamera();
        QTRY_COMPARE_WITH_TIMEOUT(manager.state(), orc::ConnectionState::Disconnected, 1000);
        QVERIFY(manager.activeDevice().model.isEmpty());
        QVERIFY(stateSpy.count() >= 2);
    }

    void sessionManagerReportsConnectionErrors() {
        auto backend = std::make_unique<MockCameraBackend>();
        backend->connectResult = orc::CameraResult::failure(
            orc::CameraErrorCode::UsbClaimFailed,
            QStringLiteral("Could not claim USB device"));

        orc::CameraSessionManager manager(std::move(backend));
        QSignalSpy errorSpy(&manager, &orc::CameraSessionManager::errorOccurred);

        manager.connectToCamera();
        QTRY_COMPARE_WITH_TIMEOUT(manager.state(), orc::ConnectionState::Error, 1000);
        QCOMPARE(errorSpy.count(), 1);
        QVERIFY(manager.lastError().contains(QStringLiteral("USB")));
    }
};

QTEST_MAIN(TestPhase1Core)
#include "TestPhase1Core.moc"
