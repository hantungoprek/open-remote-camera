#pragma once

#include <QImage>
#include <QString>
#include <QWidget>

class QHBoxLayout;
class QLabel;
class QScrollArea;

namespace orc {

/**
 * @brief Horizontal strip displaying thumbnails of recent captured photos.
 *
 * Bounded to a fixed maximum number of items to keep memory usage predictable.
 */
class ThumbnailStripWidget final : public QWidget {
    Q_OBJECT

public:
    explicit ThumbnailStripWidget(QWidget* parent = nullptr);

    int count() const;

public slots:
    void addCapture(const QString& filePath, const QImage& thumbnail);

private:
    static constexpr int kMaxThumbnails = 50;

    QScrollArea* scrollArea_ = nullptr;
    QWidget* container_ = nullptr;
    QHBoxLayout* stripLayout_ = nullptr;
    QLabel* emptyLabel_ = nullptr;
    QList<QWidget*> items_;
};

} // namespace orc
