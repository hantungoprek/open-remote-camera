#include "ui/LiveViewWidget.h"

#include <QFontDatabase>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPaintEvent>

#include <algorithm>

namespace orc {

LiveViewWidget::LiveViewWidget(QWidget* parent)
    : QWidget(parent) {
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMinimumSize(480, 320);
    setFocusPolicy(Qt::ClickFocus);
}

void LiveViewWidget::setFrame(const QImage& frame) {
    if (showingCapturedImage_) {
        return;
    }
    currentFrame_ = frame;
    update();
}

void LiveViewWidget::showCapturedImage(const QImage& image) {
    if (image.isNull()) {
        return;
    }
    currentFrame_ = image;
    showingCapturedImage_ = true;
    emit capturedImageDisplayChanged(true);
    update();
}

void LiveViewWidget::resumeLiveFrames() {
    if (!showingCapturedImage_) {
        return;
    }
    showingCapturedImage_ = false;
    emit capturedImageDisplayChanged(false);
    update();
}

void LiveViewWidget::clearFrame() {
    currentFrame_ = QImage();
    showingCapturedImage_ = false;
    panOffset_ = QPoint();
    emit capturedImageDisplayChanged(false);
    update();
}

void LiveViewWidget::setLiveViewActive(bool active) {
    if (liveViewActive_ != active) {
        liveViewActive_ = active;
        if (!active) {
            currentFrame_ = QImage();
            showingCapturedImage_ = false;
            panOffset_ = QPoint();
            emit capturedImageDisplayChanged(false);
        }
        update();
    }
}

void LiveViewWidget::setZoomMode(PreviewZoomMode mode) {
    if (zoomMode_ != mode) {
        zoomMode_ = mode;
        panOffset_ = QPoint();
        update();
    }
}

void LiveViewWidget::setMagnifierEnabled(bool enabled) {
    if (magnifierEnabled_ != enabled) {
        magnifierEnabled_ = enabled;
        update();
    }
}

QRect LiveViewWidget::computeTargetRect() const {
    if (currentFrame_.isNull()) {
        return {};
    }

    QSize scaledSize;
    switch (zoomMode_) {
    case PreviewZoomMode::Fit:
        scaledSize = currentFrame_.size().scaled(size(), Qt::KeepAspectRatio);
        break;
    case PreviewZoomMode::Percent50:
        scaledSize = currentFrame_.size() * 0.5;
        break;
    case PreviewZoomMode::Percent100:
        scaledSize = currentFrame_.size();
        break;
    case PreviewZoomMode::Percent200:
        scaledSize = currentFrame_.size() * 2.0;
        break;
    }

    const int x = (width() - scaledSize.width()) / 2 + panOffset_.x();
    const int y = (height() - scaledSize.height()) / 2 + panOffset_.y();
    return QRect(QPoint(x, y), scaledSize);
}

QString LiveViewWidget::zoomLabel() const {
    switch (zoomMode_) {
    case PreviewZoomMode::Fit:
        return QStringLiteral("Fit");
    case PreviewZoomMode::Percent50:
        return QStringLiteral("50%");
    case PreviewZoomMode::Percent100:
        return QStringLiteral("100%");
    case PreviewZoomMode::Percent200:
        return QStringLiteral("200%");
    }
    return QStringLiteral("Fit");
}

void LiveViewWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.fillRect(rect(), QColor(0x12, 0x13, 0x16));

    if (currentFrame_.isNull()) {
        painter.setPen(QColor(0x9A, 0xA1, 0xAE));
        const QString message = liveViewActive_
            ? QStringLiteral("Waiting for Live View frame...")
            : QStringLiteral("Camera connected. Click Start Live View (L) to begin preview.");
        painter.drawText(rect(), Qt::AlignCenter | Qt::TextWordWrap, message);
        return;
    }

    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
    const QRect targetRect = computeTargetRect();
    painter.drawImage(targetRect, currentFrame_);

    // Subtle resolution and zoom readout in top-left corner.
    const QFont monoFont = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    painter.setFont(monoFont);
    const QString hudText = QStringLiteral("%1x%2 | %3")
        .arg(currentFrame_.width())
        .arg(currentFrame_.height())
        .arg(zoomLabel());
    const QFontMetrics fm(monoFont);
    const QRect hudRect(12, 12, fm.horizontalAdvance(hudText) + 16, fm.height() + 10);
    painter.setPen(QColor(0x2C, 0x30, 0x38));
    painter.setBrush(QColor(0x1C, 0x1E, 0x22, 220));
    painter.drawRoundedRect(hudRect, 4, 4);
    painter.setPen(QColor(0xEA, 0xEC, 0xEF));
    painter.drawText(hudRect, Qt::AlignCenter, hudText);

    // Software Focus Magnifier loupe (clearly labeled as preview magnification).
    if (magnifierEnabled_) {
        constexpr int kLoupeSize = 180;
        constexpr double kLoupeFactor = 2.5;

        const int centerX = std::clamp(
            static_cast<int>(magnifierNormalizedPos_.x() * currentFrame_.width()),
            0, currentFrame_.width() - 1);
        const int centerY = std::clamp(
            static_cast<int>(magnifierNormalizedPos_.y() * currentFrame_.height()),
            0, currentFrame_.height() - 1);

        const int cropW = std::max(16, static_cast<int>(kLoupeSize / kLoupeFactor));
        const int cropH = std::max(16, static_cast<int>(kLoupeSize / kLoupeFactor));
        const int cropX = std::clamp(centerX - cropW / 2, 0, std::max(0, currentFrame_.width() - cropW));
        const int cropY = std::clamp(centerY - cropH / 2, 0, std::max(0, currentFrame_.height() - cropH));
        const QImage crop = currentFrame_.copy(cropX, cropY,
            std::min(cropW, currentFrame_.width() - cropX),
            std::min(cropH, currentFrame_.height() - cropY));

        // Position loupe in bottom-right corner of the canvas so it stays predictable.
        const QRect loupeRect(width() - kLoupeSize - 16, height() - kLoupeSize - 16, kLoupeSize, kLoupeSize);
        if (loupeRect.left() > 16 && loupeRect.top() > 16) {
            painter.save();
            QPainterPath clip;
            clip.addRoundedRect(loupeRect, 6, 6);
            painter.setClipPath(clip);
            painter.drawImage(loupeRect, crop);
            painter.restore();

            painter.setPen(QPen(QColor(0xE0, 0x4F, 0x33), 2));
            painter.setBrush(Qt::NoBrush);
            painter.drawRoundedRect(loupeRect, 6, 6);

            // Crosshair at loupe center
            const QPoint lc = loupeRect.center();
            painter.setPen(QPen(QColor(0xE0, 0x4F, 0x33, 180), 1));
            painter.drawLine(lc.x() - 10, lc.y(), lc.x() + 10, lc.y());
            painter.drawLine(lc.x(), lc.y() - 10, lc.x(), lc.y() + 10);

            // Target marker on main preview
            const QPoint targetMarker(
                targetRect.left() + static_cast<int>(magnifierNormalizedPos_.x() * targetRect.width()),
                targetRect.top() + static_cast<int>(magnifierNormalizedPos_.y() * targetRect.height()));
            painter.setPen(QPen(QColor(0xE0, 0x4F, 0x33), 1));
            painter.drawRect(targetMarker.x() - 10, targetMarker.y() - 10, 20, 20);

            // Honest label distinguishing software preview zoom from camera optical/sensor zoom
            const QString magLabel = QStringLiteral("Focus Loupe 2.5x (Preview)");
            const QRect magLabelRect(loupeRect.left(), loupeRect.top() - 22, loupeRect.width(), 18);
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(0x1C, 0x1E, 0x22, 220));
            painter.drawRoundedRect(magLabelRect, 3, 3);
            painter.setPen(QColor(0xEA, 0xEC, 0xEF));
            painter.drawText(magLabelRect, Qt::AlignCenter, magLabel);
        }
    }
}

void LiveViewWidget::updateMagnifierFocusFromPos(const QPoint& widgetPos) {
    const QRect targetRect = computeTargetRect();
    if (targetRect.width() <= 0 || targetRect.height() <= 0) {
        return;
    }
    const double nx = std::clamp(
        static_cast<double>(widgetPos.x() - targetRect.left()) / targetRect.width(),
        0.0, 1.0);
    const double ny = std::clamp(
        static_cast<double>(widgetPos.y() - targetRect.top()) / targetRect.height(),
        0.0, 1.0);
    magnifierNormalizedPos_ = QPointF(nx, ny);
    update();
}

void LiveViewWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton && !currentFrame_.isNull()) {
        if (magnifierEnabled_) {
            draggingMagnifier_ = true;
            updateMagnifierFocusFromPos(event->pos());
            event->accept();
            return;
        }
        if (zoomMode_ != PreviewZoomMode::Fit) {
            draggingPan_ = true;
            lastDragPos_ = event->pos();
            setCursor(Qt::ClosedHandCursor);
            event->accept();
            return;
        }
    }
    QWidget::mousePressEvent(event);
}

void LiveViewWidget::mouseMoveEvent(QMouseEvent* event) {
    if (draggingMagnifier_) {
        updateMagnifierFocusFromPos(event->pos());
        event->accept();
        return;
    }
    if (draggingPan_) {
        const QPoint delta = event->pos() - lastDragPos_;
        lastDragPos_ = event->pos();
        panOffset_ += delta;
        update();
        event->accept();
        return;
    }
    QWidget::mouseMoveEvent(event);
}

void LiveViewWidget::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        draggingMagnifier_ = false;
        if (draggingPan_) {
            draggingPan_ = false;
            unsetCursor();
        }
    }
    QWidget::mouseReleaseEvent(event);
}

void LiveViewWidget::mouseDoubleClickEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        emit fullscreenToggleRequested();
        event->accept();
        return;
    }
    QWidget::mouseDoubleClickEvent(event);
}

} // namespace orc
