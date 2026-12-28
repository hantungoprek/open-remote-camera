#include "application/CameraSessionManager.h"
#include "camera/interfaces/ICameraBackend.h"
#include "ui/ThumbnailStripWidget.h"

#include <QBuffer>
#include <QFile>
#include <QImage>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest>

namespace {

QByteArray makeJpeg(const QColor& color) {
    QImage img(120, 80, QImage::Format_RGB32);
    img.fill(color);
    QByteArray bytes;
    QBuffer buf(&bytes);
    buf.open(QIODevice::WriteOnly);
    img.save(&buf, "JPEG");
    return bytes;
}

class MockPhase3Backend final : public orc::ICameraBackend {
public:
    bool connected = false;
    bool pendingPhysicalCapture = false;
    QByteArray payload = makeJpeg(Qt::darkCyan);

    QList<orc::CameraDeviceInfo> detectCameras(orc::CameraResult& outResult) override {
        outResult = orc::CameraResult::success();
        return {{QStringLiteral("Canon EOS 60D"), QStringLiteral("usb:020,015")}};
    }

    orc::CameraResult connectCamera(const QString&) override {
        connected = true;
        return orc::CameraResult::success();
    }

    void disconnectCamera() override { connected = false; }
    bool isConnected() const override { return connected; }

    orc::CameraDeviceInfo connectedDevice() const override {
        return connected
            ? orc::CameraDeviceInfo{QStringLiteral("Canon EOS 60D"), QStringLiteral("usb:020,015")}
            : orc::CameraDeviceInfo{};
    }

    orc::CameraResult capturePreviewFrame(QByteArray&) override {
        return orc::CameraResult::failure(orc::CameraErrorCode::NotSupported, QStringLiteral("Not needed"));
    }

    orc::CameraResult captureImage(orc::CaptureResult& outCapture) override {
        outCapture.imageData = payload;
        outCapture.suggestedFilename = QStringLiteral("IMG_0001.JPG");
        outCapture.mimeType = QStringLiteral("image/jpeg");
        return orc::CameraResult::success();
    }

    orc::CameraResult pollCapturedImage(orc::CaptureResult& outCapture, bool& captureAvailable) override {
        captureAvailable = pendingPhysicalCapture;
        if (captureAvailable) {
            pendingPhysicalCapture = false;
            outCapture.imageData = payload;
            outCapture.suggestedFilename = QStringLiteral("IMG_PHYSICAL.JPG");
            outCapture.mimeType = QStringLiteral("image/jpeg");
        }
        return orc::CameraResult::success();
    }

    orc::CameraResult getParameter(const QString&, orc::CameraParameter&) override {
        return orc::CameraResult::failure(orc::CameraErrorCode::NotSupported, QStringLiteral("Not needed"));
    }

    orc::CameraResult setParameter(const QString&, const QString&) override {
        return orc::CameraResult::failure(orc::CameraErrorCode::NotSupported, QStringLiteral("Not needed"));
    }
};

} // namespace

class TestPhase3StorageTransfer final : public QObject {
    Q_OBJECT

private slots:
    void physicalShutterCaptureIsAutomaticallySaved() {
        QTemporaryDir tempDir;
        QVERIFY(tempDir.isValid());

        auto backend = std::make_unique<MockPhase3Backend>();
        backend->pendingPhysicalCapture = true;
        orc::CameraSessionManager manager(std::move(backend));
        manager.setCaptureDirectory(tempDir.path());

        QSignalSpy savedSpy(&manager, &orc::CameraSessionManager::captureSaved);
        manager.connectToCamera();
        QTRY_COMPARE_WITH_TIMEOUT(manager.state(), orc::ConnectionState::Connected, 1000);
        QTRY_COMPARE_WITH_TIMEOUT(savedSpy.count(), 1, 1500);

        const QString savedPath = savedSpy.first().first().toString();
        QVERIFY(savedPath.endsWith(QStringLiteral("IMG_PHYSICAL.JPG")));
        QVERIFY(QFile::exists(savedPath));
    }

    void asyncCaptureSavesUniqueFilesAndEmitsThumbnail() {
        QTemporaryDir tempDir;
        QVERIFY(tempDir.isValid());

        auto backend = std::make_unique<MockPhase3Backend>();
        orc::CameraSessionManager manager(std::move(backend));

        manager.connectToCamera();
        QTRY_COMPARE_WITH_TIMEOUT(manager.state(), orc::ConnectionState::Connected, 1000);

        QSignalSpy progressSpy(&manager, &orc::CameraSessionManager::transferProgressChanged);
        QSignalSpy savedSpy(&manager, &orc::CameraSessionManager::captureSaved);

        manager.triggerShutter(tempDir.path());
        QVERIFY(savedSpy.wait(1000));
        QVERIFY(progressSpy.count() >= 2);
        QCOMPARE(progressSpy.last().first().toInt(), 100);

        const QString firstPath = savedSpy.first().at(0).toString();
        const QImage thumb = savedSpy.first().at(1).value<QImage>();
        QVERIFY(firstPath.endsWith(QStringLiteral("IMG_0001.JPG")));
        QVERIFY(!thumb.isNull());

        // Trigger second capture with same filename and ensure no overwrite.
        manager.triggerShutter(tempDir.path());
        QTRY_COMPARE_WITH_TIMEOUT(savedSpy.count(), 2, 1000);
        const QString secondPath = savedSpy.at(1).at(0).toString();
        QVERIFY(secondPath != firstPath);
        QVERIFY(secondPath.endsWith(QStringLiteral("IMG_0001_1.JPG")));
        QVERIFY(QFile::exists(firstPath));
        QVERIFY(QFile::exists(secondPath));
    }

    void unwritableDestinationEmitsSaveFailed() {
        QTemporaryDir tempDir;
        QVERIFY(tempDir.isValid());

        // Create a regular file and pass it as a directory path to trigger write failure.
        const QString blockerFile = tempDir.filePath(QStringLiteral("not_a_dir"));
        QFile f(blockerFile);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write("x");
        f.close();

        auto backend = std::make_unique<MockPhase3Backend>();
        orc::CameraSessionManager manager(std::move(backend));
        manager.connectToCamera();
        QTRY_COMPARE_WITH_TIMEOUT(manager.state(), orc::ConnectionState::Connected, 1000);

        QSignalSpy failedSpy(&manager, &orc::CameraSessionManager::captureSaveFailed);
        manager.triggerShutter(blockerFile);
        QVERIFY(failedSpy.wait(1000));
        QVERIFY(!failedSpy.first().first().toString().isEmpty());
    }

    void thumbnailStripBoundsHistoryToFiftyItems() {
        orc::ThumbnailStripWidget strip;
        const QImage thumb(96, 64, QImage::Format_RGB32);
        for (int i = 0; i < 55; ++i) {
            strip.addCapture(QStringLiteral("/tmp/IMG_%1.JPG").arg(i), thumb);
        }
        QCOMPARE(strip.count(), 50);
    }
};

QTEST_MAIN(TestPhase3StorageTransfer)
#include "TestPhase3StorageTransfer.moc"
