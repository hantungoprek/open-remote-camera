#include "settings/SettingsService.h"

#include <QDir>
#include <QSettings>
#include <QStandardPaths>

namespace orc {

namespace {
constexpr auto kOrgName = "OpenRemoteCamera";
constexpr auto kAppName = "OpenRemoteCamera";
constexpr auto kKeyCaptureDir = "storage/captureDirectory";
constexpr auto kKeyControlPanelVisible = "ui/controlPanelVisible";
} // namespace

QString SettingsService::captureDirectory() const {
    QSettings settings(kOrgName, kAppName);
    const QString defaultDir = QDir(QStandardPaths::writableLocation(QStandardPaths::PicturesLocation))
                                   .filePath(QStringLiteral("OpenRemoteCamera"));
    return settings.value(kKeyCaptureDir, defaultDir).toString();
}

void SettingsService::setCaptureDirectory(const QString& path) {
    QSettings settings(kOrgName, kAppName);
    settings.setValue(kKeyCaptureDir, path);
}

bool SettingsService::controlPanelVisible() const {
    QSettings settings(kOrgName, kAppName);
    return settings.value(kKeyControlPanelVisible, true).toBool();
}

void SettingsService::setControlPanelVisible(bool visible) {
    QSettings settings(kOrgName, kAppName);
    settings.setValue(kKeyControlPanelVisible, visible);
}

} // namespace orc
