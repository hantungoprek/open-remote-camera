#pragma once

#include <QImage>
#include <QPoint>
#include <QPointF>
#include <QWidget>

namespace orc {

enum class PreviewZoomMode {
    Fit,
    Percent50,
    Percent100,
    Percent200
};

/**
 * @brief Aspect-ratio-preserving Live View canvas with zoom modes, panning,
 *        and a software Focus Magnifier loupe.
 */
class LiveViewWidget final : public QWidget {
    Q_OBJECT

public:
    explicit LiveViewWidget(QWidget* parent = nullptr);

    PreviewZoomMode zoomMode() const { return zoomMode_; }
    bool isMagnifierEnabled() const { return magnifierEnabled_; }
    bool isShowingCapturedImage() const { return showingCapturedImage_; }

public slots:
    void setFrame(const QImage& frame);
    void showCapturedImage(const QImage& image);
    void resumeLiveFrames();
    void clearFrame();
    void setLiveViewActive(bool active);
    void setZoomMode(orc::PreviewZoomMode mode);
    void setMagnifierEnabled(bool enabled);

signals:
    void fullscreenToggleRequested();
    void capturedImageDisplayChanged(bool showing);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;

private:
    QRect computeTargetRect() const;
    void updateMagnifierFocusFromPos(const QPoint& widgetPos);
    QString zoomLabel() const;

    QImage currentFrame_;
    bool liveViewActive_ = false;
    bool showingCapturedImage_ = false;
    PreviewZoomMode zoomMode_ = PreviewZoomMode::Fit;
    bool magnifierEnabled_ = false;

    QPoint panOffset_;
    QPoint lastDragPos_;
    bool draggingPan_ = false;
    bool draggingMagnifier_ = false;
    QPointF magnifierNormalizedPos_{0.5, 0.5};
};

} // namespace orc

Q_DECLARE_METATYPE(orc::PreviewZoomMode)
