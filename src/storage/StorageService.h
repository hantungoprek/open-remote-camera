#pragma once

#include <QByteArray>
#include <QString>

namespace orc {

struct StorageSaveResult {
    bool ok = false;
    QString savedPath;
    QString errorMessage;
};

/**
 * @brief Handles safe, non-destructive photo file persistence.
 */
class StorageService {
public:
    StorageSaveResult saveCapture(
        const QByteArray& data,
        const QString& directoryPath,
        const QString& suggestedFilename) const;

    static QString resolveUniqueFilePath(
        const QString& directoryPath,
        const QString& suggestedFilename);
};

} // namespace orc
