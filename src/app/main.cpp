#include "application/CameraSessionManager.h"
#include "camera/backends/gphoto2/GPhoto2Backend.h"
#include "settings/SettingsService.h"
#include "storage/StorageService.h"
#include "ui/MainWindow.h"

#include <QApplication>

#include <memory>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Open Remote Camera"));
    app.setOrganizationName(QStringLiteral("OpenRemoteCamera"));

    auto backend = std::make_unique<orc::GPhoto2Backend>();
    orc::CameraSessionManager sessionManager(std::move(backend));
    orc::SettingsService settingsService;
    orc::StorageService storageService;

    orc::MainWindow window(&sessionManager, &settingsService, &storageService);
    window.show();

    return app.exec();
}
