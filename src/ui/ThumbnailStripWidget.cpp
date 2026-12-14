#include "ui/ThumbnailStripWidget.h"

#include <QDesktopServices>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QPixmap>
#include <QScrollArea>
#include <QToolButton>
#include <QUrl>

namespace orc {

ThumbnailStripWidget::ThumbnailStripWidget(QWidget* parent)
    : QWidget(parent) {
    setObjectName(QStringLiteral("ThumbnailStrip"));
    setFixedHeight(112);

    auto* rootLayout = new QHBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    scrollArea_ = new QScrollArea(this);
    scrollArea_->setWidgetResizable(true);
    scrollArea_->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea_->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea_->setFrameShape(QFrame::NoFrame);

    container_ = new QWidget(scrollArea_);
    container_->setObjectName(QStringLiteral("ThumbnailContainer"));
    stripLayout_ = new QHBoxLayout(container_);
    stripLayout_->setContentsMargins(12, 8, 12, 8);
    stripLayout_->setSpacing(10);
    stripLayout_->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    emptyLabel_ = new QLabel(QStringLiteral("Recent captures will appear here."), container_);
    emptyLabel_->setObjectName(QStringLiteral("StatusText"));
    stripLayout_->addWidget(emptyLabel_);

    scrollArea_->setWidget(container_);
    rootLayout->addWidget(scrollArea_);
}

int ThumbnailStripWidget::count() const {
    return items_.size();
}

void ThumbnailStripWidget::addCapture(const QString& filePath, const QImage& thumbnail) {
    emptyLabel_->setVisible(false);

    const QFileInfo info(filePath);
    auto* btn = new QToolButton(container_);
    btn->setObjectName(QStringLiteral("ThumbnailItem"));
    btn->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    btn->setIconSize(QSize(96, 64));
    btn->setFixedSize(112, 92);
    btn->setText(info.fileName());
    btn->setToolTip(QStringLiteral("Open %1").arg(filePath));

    if (!thumbnail.isNull()) {
        btn->setIcon(QIcon(QPixmap::fromImage(thumbnail)));
    }

    connect(btn, &QToolButton::clicked, this, [filePath]() {
        QDesktopServices::openUrl(QUrl::fromLocalFile(filePath));
    });

    stripLayout_->insertWidget(0, btn);
    items_.prepend(btn);

    while (items_.size() > kMaxThumbnails) {
        QWidget* oldest = items_.takeLast();
        stripLayout_->removeWidget(oldest);
        oldest->deleteLater();
    }
}

} // namespace orc
