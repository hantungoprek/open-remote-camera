#include "storage/StorageService.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStorageInfo>

namespace orc {

QString StorageService::resolveUniqueFilePath(
    const QString& directoryPath,
    const QString& suggestedFilename) {
    const QDir dir(directoryPath);
    const QString safeName = QFileInfo(suggestedFilename).fileName().isEmpty()
        ? QStringLiteral("capture.jpg")
        : QFileInfo(suggestedFilename).fileName();

    const QFileInfo baseInfo(safeName);
    const QString stem = baseInfo.completeBaseName();
    const QString ext = baseInfo.suffix();

    QString candidate = dir.filePath(safeName);
    int counter = 1;
    while (QFileInfo::exists(candidate)) {
        const QString numberedName = ext.isEmpty()
            ? QStringLiteral("%1_%2").arg(stem).arg(counter)
            : QStringLiteral("%1_%2.%3").arg(stem).arg(counter).arg(ext);
        candidate = dir.filePath(numberedName);
        ++counter;
    }
    return candidate;
}

StorageSaveResult StorageService::saveCapture(
    const QByteArray& data,
    const QString& directoryPath,
    const QString& suggestedFilename) const {
    if (data.isEmpty()) {
        return {false, {}, QStringLiteral("Cannot save an empty image buffer.")};
    }
    if (directoryPath.trimmed().isEmpty()) {
        return {false, {}, QStringLiteral("Destination folder is not configured.")};
    }

    QDir dir(directoryPath);
    if (!dir.exists() && !dir.mkpath(QStringLiteral("."))) {
        return {false, {}, QStringLiteral("Cannot create destination folder: %1").arg(directoryPath)};
    }

    const QFileInfo dirInfo(directoryPath);
    if (!dirInfo.isDir() || !dirInfo.isWritable()) {
        return {false, {}, QStringLiteral("Destination folder is not writable: %1").arg(directoryPath)};
    }

    const QStorageInfo storageInfo(directoryPath);
    if (storageInfo.isValid() && storageInfo.bytesAvailable() >= 0 &&
        storageInfo.bytesAvailable() < data.size()) {
        return {false, {}, QStringLiteral("Not enough disk space in destination folder.")};
    }

    const QString targetPath = resolveUniqueFilePath(directoryPath, suggestedFilename);
    QFile file(targetPath);
    if (!file.open(QIODevice::WriteOnly)) {
        return {false, {}, QStringLiteral("Failed to open file for writing: %1").arg(file.errorString())};
    }

    const qint64 written = file.write(data);
    if (written != data.size() || !file.flush()) {
        file.close();
        QFile::remove(targetPath);
        return {false, {}, QStringLiteral("Failed to write complete image to disk.")};
    }

    file.close();
    return {true, targetPath, {}};
}

} // namespace orc
