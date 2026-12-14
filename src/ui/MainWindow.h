#pragma once

#include "application/CameraSessionManager.h"
#include "settings/SettingsService.h"
#include "storage/StorageService.h"

#include <QMainWindow>
#include <QMap>

class QComboBox;
class QLabel;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class QStackedWidget;
class QWidget;

namespace orc {

class LiveViewWidget;
class ThumbnailStripWidget;

/**
 * @brief Main application window implementing the Live View-first dark instrument layout.
 */
class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(
        CameraSessionManager* sessionManager,
        SettingsService* settingsService,
        StorageService* storageService,
        QWidget* parent = nullptr);

private slots:
    void onDetectClicked();
    void onConnectToggleClicked();
    void onLiveViewToggleClicked();
    void onZoomComboChanged(int index);
    void onMagnifierToggled(bool checked);
    void onFullscreenToggleRequested();
    void onExitFullscreenRequested();
    void onBrowseFolderClicked();
    void onOpenFolderClicked();
    void onToggleControlRail();
    void onToggleLogClicked();

    void onShutterClicked();
    void onAutofocusClicked();
    void onRefreshParamsClicked();
    void onParameterComboChanged(const QString& key, QComboBox* combo);

    void onCamerasDetected(const QList<orc::CameraDeviceInfo>& cameras);
    void onStateChanged(orc::ConnectionState state);
    void onLiveViewStateChanged(bool active);
    void onBusyStateChanged(bool busy);
    void onActiveDeviceChanged(const orc::CameraDeviceInfo& device);
    void onParametersUpdated(const QList<orc::CameraParameter>& parameters);
    void onTransferProgressChanged(int percent, const QString& statusText);
    void onCaptureSaved(const QString& savedPath, const QImage& thumbnail);
    void onCaptureSaveFailed(const QString& errorMessage);
    void onErrorOccurred(const QString& message);
    void onLogMessage(const QString& entry);

private:
    void setupUi();
    void applyDarkInstrumentTheme();
    void updateConnectionUi(ConnectionState state);
    void updateActionButtons();
    void updateStorageSpaceLabel();

    CameraSessionManager* sessionManager_ = nullptr;
    SettingsService* settingsService_ = nullptr;
    StorageService* storageService_ = nullptr;

    // Top status bar
    QWidget* topBar_ = nullptr;
    QLabel* statusDot_ = nullptr;
    QLabel* statusText_ = nullptr;
    QComboBox* cameraCombo_ = nullptr;
    QPushButton* detectBtn_ = nullptr;
    QPushButton* connectBtn_ = nullptr;
    QPushButton* liveViewBtn_ = nullptr;
    QComboBox* zoomCombo_ = nullptr;
    QPushButton* magnifierBtn_ = nullptr;
    QPushButton* fullscreenBtn_ = nullptr;
    QPushButton* railToggleBtn_ = nullptr;

    // Live View area (dominant workspace)
    QStackedWidget* previewStack_ = nullptr;
    QLabel* emptyStateLabel_ = nullptr;
    QLabel* connectingStateLabel_ = nullptr;
    QLabel* errorStateLabel_ = nullptr;
    LiveViewWidget* liveViewWidget_ = nullptr;
    ThumbnailStripWidget* thumbnailStrip_ = nullptr;

    // Collapsible right control rail
    QWidget* controlRail_ = nullptr;
    QPushButton* shutterBtn_ = nullptr;
    QPushButton* autofocusBtn_ = nullptr;
    QLabel* exposureModeValue_ = nullptr;
    QMap<QString, QComboBox*> paramCombos_;
    QPushButton* refreshParamsBtn_ = nullptr;
    QProgressBar* transferProgressBar_ = nullptr;
    QLabel* transferStatusLabel_ = nullptr;
    QLabel* lastCaptureLabel_ = nullptr;

    QLabel* folderPathLabel_ = nullptr;
    QLabel* diskSpaceLabel_ = nullptr;
    QPushButton* browseFolderBtn_ = nullptr;
    QPushButton* openFolderBtn_ = nullptr;
    QPushButton* logToggleBtn_ = nullptr;
    QPlainTextEdit* diagnosticLog_ = nullptr;

    bool isFullscreen_ = false;
};

} // namespace orc
