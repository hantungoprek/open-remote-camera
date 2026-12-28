#include "ui/LiveViewWidget.h"

#include <QImage>
#include <QSignalSpy>
#include <QtTest>

class TestPhase4UiRefinement final : public QObject {
    Q_OBJECT

private slots:
    void capturedImageStaysVisibleUntilLiveFramesResume() {
        orc::LiveViewWidget widget;
        widget.resize(640, 480);
        widget.setLiveViewActive(true);

        QImage captured(64, 64, QImage::Format_RGB32);
        captured.fill(Qt::red);
        widget.showCapturedImage(captured);

        QImage liveFrame(64, 64, QImage::Format_RGB32);
        liveFrame.fill(Qt::blue);
        widget.setFrame(liveFrame);
        QVERIFY(widget.isShowingCapturedImage());

        QImage rendered(widget.size(), QImage::Format_RGB32);
        rendered.fill(Qt::black);
        widget.render(&rendered);
        QCOMPARE(rendered.pixelColor(widget.rect().center()), QColor(Qt::red));

        widget.resumeLiveFrames();
        widget.setFrame(liveFrame);
        QVERIFY(!widget.isShowingCapturedImage());
        rendered.fill(Qt::black);
        widget.render(&rendered);
        QCOMPARE(rendered.pixelColor(widget.rect().center()), QColor(Qt::blue));
    }

    void zoomModesAndMagnifierRenderWithoutError() {
        orc::LiveViewWidget widget;
        widget.resize(800, 600);

        QImage frame(1056, 704, QImage::Format_RGB32);
        frame.fill(Qt::darkBlue);
        widget.setLiveViewActive(true);
        widget.setFrame(frame);

        widget.setZoomMode(orc::PreviewZoomMode::Fit);
        QCOMPARE(widget.zoomMode(), orc::PreviewZoomMode::Fit);
        widget.repaint();

        widget.setZoomMode(orc::PreviewZoomMode::Percent50);
        QCOMPARE(widget.zoomMode(), orc::PreviewZoomMode::Percent50);
        widget.repaint();

        widget.setZoomMode(orc::PreviewZoomMode::Percent100);
        QCOMPARE(widget.zoomMode(), orc::PreviewZoomMode::Percent100);
        widget.repaint();

        widget.setZoomMode(orc::PreviewZoomMode::Percent200);
        QCOMPARE(widget.zoomMode(), orc::PreviewZoomMode::Percent200);
        widget.repaint();

        widget.setMagnifierEnabled(true);
        QVERIFY(widget.isMagnifierEnabled());
        widget.repaint();

        // Click on the preview to move magnifier target, then disable.
        QTest::mouseClick(&widget, Qt::LeftButton, Qt::NoModifier, QPoint(200, 150));
        widget.repaint();

        widget.setMagnifierEnabled(false);
        QVERIFY(!widget.isMagnifierEnabled());
    }

    void doubleClickRequestsFullscreenToggle() {
        orc::LiveViewWidget widget;
        widget.resize(640, 480);

        QSignalSpy spy(&widget, &orc::LiveViewWidget::fullscreenToggleRequested);
        QTest::mouseDClick(&widget, Qt::LeftButton, Qt::NoModifier, QPoint(320, 240));
        QCOMPARE(spy.count(), 1);
    }
};

QTEST_MAIN(TestPhase4UiRefinement)
#include "TestPhase4UiRefinement.moc"
