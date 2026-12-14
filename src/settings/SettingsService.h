#pragma once

#include <QString>

namespace orc {

/**
 * @brief Persists user preferences (capture folder, panel layout).
 */
class SettingsService {
public:
    QString captureDirectory() const;
    void setCaptureDirectory(const QString& path);

    bool controlPanelVisible() const;
    void setControlPanelVisible(bool visible);
};

} // namespace orc
