#include "ui/MainWindow.h"

#include "ui/LiveViewWidget.h"
#include "ui/ThumbnailStripWidget.h"

#include <QComboBox>
#include <QDesktopServices>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QFontDatabase>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLabel>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QScrollArea>
#include <QShortcut>
#include <QSignalBlocker>
#include <QStackedWidget>
#include <QStorageInfo>
#include <QUrl>
#include <QVBoxLayout>
#include <QWidget>

namespace orc {

MainWindow::MainWindow(
    CameraSessionManager* sessionManager,
    SettingsService* settingsService,
    StorageService* storageService,
    QWidget* parent)
    : QMainWindow(parent)
    , sessionManager_(sessionManager)
    , settingsService_(settingsService)
    , storageService_(storageService) {
    setWindowTitle(QStringLiteral("Open Remote Camera"));
    resize(1280, 800);
    setMinimumSize(880, 580);

    setupUi();
    applyDarkInstrumentTheme();
    sessionManager_->setCaptureDirectory(settingsService_->captureDirectory());

    connect(sessionManager_, &CameraSessionManager::camerasDetected,
            this, &MainWindow::onCamerasDetected);
    connect(sessionManager_, &CameraSessionManager::stateChanged,
            this, &MainWindow::onStateChanged);
    connect(sessionManager_, &CameraSessionManager::liveViewStateChanged,
            this, &MainWindow::onLiveViewStateChanged);
    connect(sessionManager_, &CameraSessionManager::busyStateChanged,
            this, &MainWindow::onBusyStateChanged);
    connect(sessionManager_, &CameraSessionManager::activeDeviceChanged,
            this, &MainWindow::onActiveDeviceChanged);
    connect(sessionManager_, &CameraSessionManager::liveViewFrameReady,
            liveViewWidget_, &LiveViewWidget::setFrame);
    connect(sessionManager_, &CameraSessionManager::imageCaptured,
            this, [this](const CaptureResult& capture) {
                QImage image;
                if (image.loadFromData(capture.imageData)) {
                    liveViewWidget_->showCapturedImage(image);
                }
            });
    connect(liveViewWidget_, &LiveViewWidget::capturedImageDisplayChanged,
            this, [this](bool showing) {
                if (showing) {
                    liveViewBtn_->setText(QStringLiteral("Return to Live View"));
                } else {
                    liveViewBtn_->setText(sessionManager_->isLiveViewActive()
                        ? QStringLiteral("Stop Live View")
                        : QStringLiteral("Start Live View"));
                }
            });
    connect(sessionManager_, &CameraSessionManager::parametersUpdated,
            this, &MainWindow::onParametersUpdated);
    connect(sessionManager_, &CameraSessionManager::transferProgressChanged,
            this, &MainWindow::onTransferProgressChanged);
    connect(sessionManager_, &CameraSessionManager::captureSaved,
            this, &MainWindow::onCaptureSaved);
    connect(sessionManager_, &CameraSessionManager::captureSaveFailed,
            this, &MainWindow::onCaptureSaveFailed);
    connect(sessionManager_, &CameraSessionManager::errorOccurred,
            this, &MainWindow::onErrorOccurred);
    connect(sessionManager_, &CameraSessionManager::logMessage,
            this, &MainWindow::onLogMessage);

    updateConnectionUi(sessionManager_->state());
    sessionManager_->detectCameras();
}

void MainWindow::setupUi() {
    auto* central = new QWidget(this);
    central->setObjectName(QStringLiteral("CentralCanvas"));
    auto* rootLayout = new QVBoxLayout(central);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    // Top instrument bar
    topBar_ = new QWidget(central);
    topBar_->setObjectName(QStringLiteral("TopBar"));
    topBar_->setFixedHeight(52);
    auto* topLayout = new QHBoxLayout(topBar_);
    topLayout->setContentsMargins(16, 8, 16, 8);
    topLayout->setSpacing(8);

    auto* titleLabel = new QLabel(QStringLiteral("Open Remote Camera"), topBar_);
    titleLabel->setObjectName(QStringLiteral("AppTitle"));

    statusDot_ = new QLabel(topBar_);
    statusDot_->setObjectName(QStringLiteral("StatusDot"));
    statusDot_->setFixedSize(10, 10);

    statusText_ = new QLabel(QStringLiteral("Disconnected"), topBar_);
    statusText_->setObjectName(QStringLiteral("StatusText"));

    cameraCombo_ = new QComboBox(topBar_);
    cameraCombo_->setMinimumWidth(210);
    cameraCombo_->setAccessibleName(QStringLiteral("Detected cameras"));

    detectBtn_ = new QPushButton(QStringLiteral("Detect"), topBar_);
    detectBtn_->setToolTip(QStringLiteral("Scan USB for connected cameras (F5)"));
    connect(detectBtn_, &QPushButton::clicked, this, &MainWindow::onDetectClicked);

    connectBtn_ = new QPushButton(QStringLiteral("Connect"), topBar_);
    connectBtn_->setObjectName(QStringLiteral("PrimaryButton"));
    connect(connectBtn_, &QPushButton::clicked, this, &MainWindow::onConnectToggleClicked);

    liveViewBtn_ = new QPushButton(QStringLiteral("Start Live View"), topBar_);
    liveViewBtn_->setToolTip(QStringLiteral("Toggle Live View stream (L)"));
    connect(liveViewBtn_, &QPushButton::clicked, this, &MainWindow::onLiveViewToggleClicked);

    zoomCombo_ = new QComboBox(topBar_);
    zoomCombo_->setToolTip(QStringLiteral("Preview zoom level (0: Fit, 1: 50%, 2: 100%, 3: 200%)"));
    zoomCombo_->addItem(QStringLiteral("Fit"), QVariant::fromValue(PreviewZoomMode::Fit));
    zoomCombo_->addItem(QStringLiteral("50%"), QVariant::fromValue(PreviewZoomMode::Percent50));
    zoomCombo_->addItem(QStringLiteral("100%"), QVariant::fromValue(PreviewZoomMode::Percent100));
    zoomCombo_->addItem(QStringLiteral("200%"), QVariant::fromValue(PreviewZoomMode::Percent200));
    connect(zoomCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onZoomComboChanged);

    magnifierBtn_ = new QPushButton(QStringLiteral("Loupe"), topBar_);
    magnifierBtn_->setCheckable(true);
    magnifierBtn_->setToolTip(QStringLiteral("Toggle 2.5x preview focus magnifier (M). Click/drag on Live View to move."));
    connect(magnifierBtn_, &QPushButton::toggled, this, &MainWindow::onMagnifierToggled);

    fullscreenBtn_ = new QPushButton(QStringLiteral("Fullscreen"), topBar_);
    fullscreenBtn_->setToolTip(QStringLiteral("Toggle fullscreen preview (F11 or double-click)"));
    connect(fullscreenBtn_, &QPushButton::clicked, this, &MainWindow::onFullscreenToggleRequested);

    railToggleBtn_ = new QPushButton(QStringLiteral("Controls"), topBar_);
    railToggleBtn_->setCheckable(true);
    railToggleBtn_->setChecked(settingsService_->controlPanelVisible());
    railToggleBtn_->setToolTip(QStringLiteral("Show or hide control rail (C)"));
    connect(railToggleBtn_, &QPushButton::clicked, this, &MainWindow::onToggleControlRail);

    topLayout->addWidget(titleLabel);
    topLayout->addSpacing(10);
    topLayout->addWidget(statusDot_);
    topLayout->addWidget(statusText_);
    topLayout->addStretch(1);
    topLayout->addWidget(cameraCombo_);
    topLayout->addWidget(detectBtn_);
    topLayout->addWidget(connectBtn_);
    topLayout->addWidget(liveViewBtn_);
    topLayout->addWidget(zoomCombo_);
    topLayout->addWidget(magnifierBtn_);
    topLayout->addWidget(fullscreenBtn_);
    topLayout->addWidget(railToggleBtn_);

    rootLayout->addWidget(topBar_);

    // Keyboard shortcuts
    connect(new QShortcut(QKeySequence(Qt::Key_F5), this), &QShortcut::activated,
            this, &MainWindow::onDetectClicked);
    connect(new QShortcut(QKeySequence(Qt::Key_L), this), &QShortcut::activated,
            this, &MainWindow::onLiveViewToggleClicked);
    connect(new QShortcut(QKeySequence(Qt::Key_M), this), &QShortcut::activated,
            this, [this]() {
                if (magnifierBtn_->isEnabled()) {
                    magnifierBtn_->toggle();
                }
            });
    connect(new QShortcut(QKeySequence(Qt::Key_C), this), &QShortcut::activated,
            this, [this]() {
                if (!isFullscreen_) {
                    railToggleBtn_->toggle();
                    onToggleControlRail();
                }
            });
    connect(new QShortcut(QKeySequence(Qt::Key_S), this), &QShortcut::activated,
            this, [this]() {
                if (shutterBtn_->isEnabled()) {
                    onShutterClicked();
                }
            });
    connect(new QShortcut(QKeySequence(Qt::Key_0), this), &QShortcut::activated,
            this, [this]() { zoomCombo_->setCurrentIndex(0); });
    connect(new QShortcut(QKeySequence(Qt::Key_1), this), &QShortcut::activated,
            this, [this]() { zoomCombo_->setCurrentIndex(1); });
    connect(new QShortcut(QKeySequence(Qt::Key_2), this), &QShortcut::activated,
            this, [this]() { zoomCombo_->setCurrentIndex(2); });
    connect(new QShortcut(QKeySequence(Qt::Key_3), this), &QShortcut::activated,
            this, [this]() { zoomCombo_->setCurrentIndex(3); });
    connect(new QShortcut(QKeySequence(Qt::Key_F11), this), &QShortcut::activated,
            this, &MainWindow::onFullscreenToggleRequested);
    connect(new QShortcut(QKeySequence(Qt::Key_Escape), this), &QShortcut::activated,
            this, &MainWindow::onExitFullscreenRequested);

    // Main workspace: dominant Live View canvas + right control rail
    auto* workspace = new QWidget(central);
    auto* workspaceLayout = new QHBoxLayout(workspace);
    workspaceLayout->setContentsMargins(0, 0, 0, 0);
    workspaceLayout->setSpacing(0);

    previewStack_ = new QStackedWidget(workspace);
    previewStack_->setObjectName(QStringLiteral("PreviewCanvas"));

    auto makeStatePage = [this](const QString& title, const QString& detail, QLabel** outLabel) {
        auto* page = new QWidget(previewStack_);
        auto* layout = new QVBoxLayout(page);
        layout->setAlignment(Qt::AlignCenter);
        layout->setSpacing(8);

        auto* heading = new QLabel(title, page);
        heading->setObjectName(QStringLiteral("StateHeading"));
        heading->setAlignment(Qt::AlignCenter);

        auto* body = new QLabel(detail, page);
        body->setObjectName(QStringLiteral("StateDetail"));
        body->setAlignment(Qt::AlignCenter);
        body->setWordWrap(true);
        body->setMaximumWidth(460);

        layout->addWidget(heading);
        layout->addWidget(body);
        *outLabel = body;
        return page;
    };

    previewStack_->addWidget(makeStatePage(
        QStringLiteral("No Camera Connected"),
        QStringLiteral("Connect your camera via USB, power it on, and click Detect (F5)."),
        &emptyStateLabel_));
    previewStack_->addWidget(makeStatePage(
        QStringLiteral("Connecting to Camera..."),
        QStringLiteral("Initializing USB session and reading device capabilities."),
        &connectingStateLabel_));
    previewStack_->addWidget(makeStatePage(
        QStringLiteral("Camera Connection Error"),
        QStringLiteral("Unable to open camera session."),
        &errorStateLabel_));

    liveViewWidget_ = new LiveViewWidget(previewStack_);
    connect(liveViewWidget_, &LiveViewWidget::fullscreenToggleRequested,
            this, &MainWindow::onFullscreenToggleRequested);
    previewStack_->addWidget(liveViewWidget_);

    auto* previewColumn = new QWidget(workspace);
    auto* previewColLayout = new QVBoxLayout(previewColumn);
    previewColLayout->setContentsMargins(0, 0, 0, 0);
    previewColLayout->setSpacing(0);
    previewColLayout->addWidget(previewStack_, 1);

    thumbnailStrip_ = new ThumbnailStripWidget(previewColumn);
    previewColLayout->addWidget(thumbnailStrip_);

    workspaceLayout->addWidget(previewColumn, 1);

    // Right control rail (scrollable so controls stay usable on laptop heights)
    auto* railScroll = new QScrollArea(workspace);
    railScroll->setObjectName(QStringLiteral("ControlRail"));
    railScroll->setWidgetResizable(true);
    railScroll->setFrameShape(QFrame::NoFrame);
    railScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    railScroll->setFixedWidth(288);
    railScroll->setVisible(settingsService_->controlPanelVisible());
    controlRail_ = railScroll;

    auto* railContent = new QWidget(railScroll);
    railContent->setObjectName(QStringLiteral("ControlRailContent"));
    auto* railLayout = new QVBoxLayout(railContent);
    railLayout->setContentsMargins(14, 14, 14, 14);
    railLayout->setSpacing(10);

    const QFont monoFont = QFontDatabase::systemFont(QFontDatabase::FixedFont);

    // 1. Primary shooting triggers (Shutter + AF)
    auto* shootHeading = new QLabel(QStringLiteral("SHUTTER & FOCUS"), controlRail_);
    shootHeading->setObjectName(QStringLiteral("SectionLabel"));
    railLayout->addWidget(shootHeading);

    auto* triggerRow = new QHBoxLayout();
    triggerRow->setSpacing(12);

    shutterBtn_ = new QPushButton(QStringLiteral("SHUTTER"), railContent);
    shutterBtn_->setObjectName(QStringLiteral("ShutterButton"));
    shutterBtn_->setFixedSize(68, 68);
    shutterBtn_->setToolTip(QStringLiteral("Release shutter and download photo (S)"));
    connect(shutterBtn_, &QPushButton::clicked, this, &MainWindow::onShutterClicked);

    autofocusBtn_ = new QPushButton(QStringLiteral("Autofocus"), controlRail_);
    autofocusBtn_->setMinimumHeight(38);
    autofocusBtn_->setToolTip(QStringLiteral("Drive camera autofocus"));
    connect(autofocusBtn_, &QPushButton::clicked, this, &MainWindow::onAutofocusClicked);

    triggerRow->addWidget(shutterBtn_);
    triggerRow->addWidget(autofocusBtn_, 1);
    railLayout->addLayout(triggerRow);

    // 2. Camera settings (Exposure + WB + Focus Mode)
    auto* settingsHeaderRow = new QHBoxLayout();
    auto* settingsHeading = new QLabel(QStringLiteral("CAMERA SETTINGS"), controlRail_);
    settingsHeading->setObjectName(QStringLiteral("SectionLabel"));
    refreshParamsBtn_ = new QPushButton(QStringLiteral("Refresh"), controlRail_);
    refreshParamsBtn_->setToolTip(QStringLiteral("Re-read parameters from camera"));
    connect(refreshParamsBtn_, &QPushButton::clicked, this, &MainWindow::onRefreshParamsClicked);
    settingsHeaderRow->addWidget(settingsHeading);
    settingsHeaderRow->addStretch(1);
    settingsHeaderRow->addWidget(refreshParamsBtn_);
    railLayout->addLayout(settingsHeaderRow);

    auto* formLayout = new QFormLayout();
    formLayout->setSpacing(8);
    formLayout->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    exposureModeValue_ = new QLabel(QStringLiteral("-"), controlRail_);
    exposureModeValue_->setObjectName(QStringLiteral("MonoValue"));
    exposureModeValue_->setFont(monoFont);
    formLayout->addRow(QStringLiteral("Mode"), exposureModeValue_);

    struct ParamField {
        const char* key;
        const char* label;
    };
    const ParamField fields[] = {
        {"iso", "ISO"},
        {"shutterspeed", "Shutter"},
        {"aperture", "Aperture"},
        {"whitebalance", "White Bal"},
        {"focusmode", "Focus"}
    };

    for (const auto& f : fields) {
        const QString key = QString::fromLatin1(f.key);
        auto* combo = new QComboBox(controlRail_);
        combo->setFont(monoFont);
        combo->setEnabled(false);
        combo->addItem(QStringLiteral("Unavailable"));
        connect(combo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, [this, key, combo](int) {
                    onParameterComboChanged(key, combo);
                });
        paramCombos_.insert(key, combo);
        formLayout->addRow(QString::fromLatin1(f.label), combo);
    }
    railLayout->addLayout(formLayout);

    // 3. Storage destination, transfer progress & last capture status
    auto* storageHeading = new QLabel(QStringLiteral("CAPTURE DESTINATION"), controlRail_);
    storageHeading->setObjectName(QStringLiteral("SectionLabel"));
    railLayout->addWidget(storageHeading);

    folderPathLabel_ = new QLabel(settingsService_->captureDirectory(), controlRail_);
    folderPathLabel_->setObjectName(QStringLiteral("MonoReadout"));
    folderPathLabel_->setWordWrap(true);
    folderPathLabel_->setFont(monoFont);
    railLayout->addWidget(folderPathLabel_);

    diskSpaceLabel_ = new QLabel(controlRail_);
    diskSpaceLabel_->setObjectName(QStringLiteral("StatusText"));
    diskSpaceLabel_->setFont(monoFont);
    railLayout->addWidget(diskSpaceLabel_);

    auto* folderBtnRow = new QHBoxLayout();
    folderBtnRow->setSpacing(8);
    browseFolderBtn_ = new QPushButton(QStringLiteral("Choose Folder..."), controlRail_);
    connect(browseFolderBtn_, &QPushButton::clicked, this, &MainWindow::onBrowseFolderClicked);
    openFolderBtn_ = new QPushButton(QStringLiteral("Open Folder"), controlRail_);
    connect(openFolderBtn_, &QPushButton::clicked, this, &MainWindow::onOpenFolderClicked);
    folderBtnRow->addWidget(browseFolderBtn_, 1);
    folderBtnRow->addWidget(openFolderBtn_);
    railLayout->addLayout(folderBtnRow);

    transferStatusLabel_ = new QLabel(QStringLiteral("Transfer: idle"), controlRail_);
    transferStatusLabel_->setObjectName(QStringLiteral("StatusText"));
    railLayout->addWidget(transferStatusLabel_);

    transferProgressBar_ = new QProgressBar(controlRail_);
    transferProgressBar_->setObjectName(QStringLiteral("TransferProgress"));
    transferProgressBar_->setRange(0, 100);
    transferProgressBar_->setValue(0);
    transferProgressBar_->setTextVisible(false);
    transferProgressBar_->setFixedHeight(6);
    railLayout->addWidget(transferProgressBar_);

    lastCaptureLabel_ = new QLabel(QStringLiteral("Last capture: none"), controlRail_);
    lastCaptureLabel_->setObjectName(QStringLiteral("StatusText"));
    lastCaptureLabel_->setWordWrap(true);
    railLayout->addWidget(lastCaptureLabel_);

    updateStorageSpaceLabel();

    // 4. Diagnostic session log
    auto* diagHeaderRow = new QHBoxLayout();
    auto* diagHeading = new QLabel(QStringLiteral("SESSION LOG"), controlRail_);
    diagHeading->setObjectName(QStringLiteral("SectionLabel"));
    logToggleBtn_ = new QPushButton(QStringLiteral("Hide Log"), controlRail_);
    logToggleBtn_->setCheckable(true);
    logToggleBtn_->setChecked(true);
    connect(logToggleBtn_, &QPushButton::clicked, this, &MainWindow::onToggleLogClicked);
    diagHeaderRow->addWidget(diagHeading);
    diagHeaderRow->addStretch(1);
    diagHeaderRow->addWidget(logToggleBtn_);

    diagnosticLog_ = new QPlainTextEdit(controlRail_);
    diagnosticLog_->setObjectName(QStringLiteral("DiagnosticLog"));
    diagnosticLog_->setReadOnly(true);
    diagnosticLog_->setFont(monoFont);
    diagnosticLog_->setMaximumBlockCount(300);

    railLayout->addLayout(diagHeaderRow);
    railLayout->addWidget(diagnosticLog_, 1);

    railScroll->setWidget(railContent);
    workspaceLayout->addWidget(railScroll);
    rootLayout->addWidget(workspace, 1);

    setCentralWidget(central);
}

void MainWindow::applyDarkInstrumentTheme() {
    setStyleSheet(QStringLiteral(R"(
        QWidget#CentralCanvas, QStackedWidget#PreviewCanvas {
            background-color: #121316;
            color: #EAECEF;
        }
        QWidget#TopBar {
            background-color: #1C1E22;
            border-bottom: 1px solid #2C3038;
        }
        QWidget#ControlRail, QWidget#ControlRailContent {
            background-color: #1C1E22;
            border-left: 1px solid #2C3038;
        }
        QLabel#AppTitle {
            color: #EAECEF;
            font-size: 14px;
            font-weight: 600;
        }
        QLabel#StatusText {
            color: #9AA1AE;
            font-size: 12px;
        }
        QLabel#SectionLabel {
            color: #9AA1AE;
            font-size: 11px;
            font-weight: 600;
        }
        QLabel#MonoValue {
            color: #EAECEF;
            font-size: 12px;
            font-weight: 600;
        }
        QLabel#StateHeading {
            color: #EAECEF;
            font-size: 18px;
            font-weight: 600;
        }
        QLabel#StateDetail {
            color: #9AA1AE;
            font-size: 13px;
        }
        QLabel#MonoReadout {
            color: #EAECEF;
            background-color: #121316;
            border: 1px solid #2C3038;
            border-radius: 4px;
            padding: 8px;
            font-size: 11px;
        }
        QPlainTextEdit#DiagnosticLog {
            background-color: #121316;
            color: #9AA1AE;
            border: 1px solid #2C3038;
            border-radius: 4px;
            padding: 6px;
            font-size: 11px;
        }
        QComboBox {
            background-color: #121316;
            color: #EAECEF;
            border: 1px solid #2C3038;
            border-radius: 4px;
            padding: 4px 8px;
            min-height: 24px;
        }
        QComboBox:disabled {
            color: #5F6673;
            background-color: #17191D;
        }
        QPushButton {
            background-color: #25282E;
            color: #EAECEF;
            border: 1px solid #2C3038;
            border-radius: 4px;
            padding: 6px 10px;
            min-height: 24px;
            font-size: 12px;
        }
        QPushButton:hover {
            background-color: #2E323A;
        }
        QPushButton:disabled {
            color: #5F6673;
            background-color: #1A1C20;
        }
        QPushButton#PrimaryButton {
            background-color: #E04F33;
            color: #EAECEF;
            border: 1px solid #E04F33;
            font-weight: 600;
        }
        QPushButton#PrimaryButton:hover {
            background-color: #C9432A;
        }
        QPushButton#ShutterButton {
            background-color: #E04F33;
            color: #EAECEF;
            border: 2px solid #EAECEF;
            border-radius: 34px;
            font-size: 11px;
            font-weight: 700;
        }
        QPushButton:checked {
            background-color: #323740;
            border-color: #E04F33;
        }
        QPushButton#ShutterButton:hover {
            background-color: #C9432A;
        }
        QPushButton#ShutterButton:disabled {
            background-color: #3A2522;
            border-color: #5F6673;
            color: #5F6673;
        }
        QWidget#ThumbnailStrip, QWidget#ThumbnailContainer {
            background-color: #1C1E22;
            border-top: 1px solid #2C3038;
        }
        QToolButton#ThumbnailItem {
            background-color: #121316;
            color: #EAECEF;
            border: 1px solid #2C3038;
            border-radius: 4px;
            padding: 4px;
            font-size: 10px;
        }
        QToolButton#ThumbnailItem:hover {
            border-color: #9AA1AE;
        }
        QToolButton#ThumbnailItem:focus {
            outline: none;
            border: 2px solid #E04F33;
        }
        QProgressBar#TransferProgress {
            background-color: #121316;
            border: 1px solid #2C3038;
            border-radius: 3px;
        }
        QProgressBar#TransferProgress::chunk {
            background-color: #E04F33;
            border-radius: 2px;
        }
        QPushButton:focus, QComboBox:focus, QPlainTextEdit:focus {
            outline: none;
            border: 2px solid #E04F33;
        }
    )"));
}

void MainWindow::onDetectClicked() {
    sessionManager_->detectCameras();
}

void MainWindow::onConnectToggleClicked() {
    if (sessionManager_->state() == ConnectionState::Connected) {
        sessionManager_->disconnectCamera();
        return;
    }
    const QString port = cameraCombo_->currentData().toString();
    sessionManager_->connectToCamera(port);
}

void MainWindow::onLiveViewToggleClicked() {
    if (sessionManager_->state() != ConnectionState::Connected) {
        return;
    }
    if (liveViewWidget_->isShowingCapturedImage()) {
        liveViewWidget_->resumeLiveFrames();
        if (!sessionManager_->isLiveViewActive()) {
            sessionManager_->startLiveView();
        }
        return;
    }
    if (sessionManager_->isLiveViewActive()) {
        sessionManager_->stopLiveView();
    } else {
        sessionManager_->startLiveView();
    }
}

void MainWindow::onZoomComboChanged(int index) {
    if (index < 0) {
        return;
    }
    const auto mode = zoomCombo_->itemData(index).value<PreviewZoomMode>();
    liveViewWidget_->setZoomMode(mode);
}

void MainWindow::onMagnifierToggled(bool checked) {
    liveViewWidget_->setMagnifierEnabled(checked);
}

void MainWindow::onFullscreenToggleRequested() {
    isFullscreen_ = !isFullscreen_;
    if (isFullscreen_) {
        topBar_->setVisible(false);
        controlRail_->setVisible(false);
        thumbnailStrip_->setVisible(false);
        showFullScreen();
    } else {
        showNormal();
        topBar_->setVisible(true);
        thumbnailStrip_->setVisible(true);
        controlRail_->setVisible(railToggleBtn_->isChecked());
    }
}

void MainWindow::onExitFullscreenRequested() {
    if (isFullscreen_) {
        onFullscreenToggleRequested();
    }
}

void MainWindow::onBrowseFolderClicked() {
    const QString current = settingsService_->captureDirectory();
    const QString chosen = QFileDialog::getExistingDirectory(
        this,
        QStringLiteral("Select Capture Destination Folder"),
        current);
    if (!chosen.isEmpty()) {
        settingsService_->setCaptureDirectory(chosen);
        sessionManager_->setCaptureDirectory(chosen);
        folderPathLabel_->setText(QDir::toNativeSeparators(chosen));
        updateStorageSpaceLabel();
    }
}

void MainWindow::onOpenFolderClicked() {
    const QString destDir = settingsService_->captureDirectory();
    QDir dir(destDir);
    if (!dir.exists()) {
        dir.mkpath(QStringLiteral("."));
    }
    QDesktopServices::openUrl(QUrl::fromLocalFile(destDir));
}

void MainWindow::onToggleControlRail() {
    const bool visible = railToggleBtn_->isChecked();
    controlRail_->setVisible(visible);
    settingsService_->setControlPanelVisible(visible);
}

void MainWindow::onToggleLogClicked() {
    const bool show = logToggleBtn_->isChecked();
    diagnosticLog_->setVisible(show);
    logToggleBtn_->setText(show ? QStringLiteral("Hide Log") : QStringLiteral("Show Log"));
}

void MainWindow::onShutterClicked() {
    sessionManager_->triggerShutter(settingsService_->captureDirectory());
}

void MainWindow::onAutofocusClicked() {
    sessionManager_->triggerAutofocus();
}

void MainWindow::onRefreshParamsClicked() {
    sessionManager_->refreshParameters();
}

void MainWindow::onParameterComboChanged(const QString& key, QComboBox* combo) {
    if (!combo->isEnabled()) {
        return;
    }
    const QString value = combo->currentText();
    if (!value.isEmpty()) {
        sessionManager_->setParameter(key, value);
    }
}

void MainWindow::onCamerasDetected(const QList<CameraDeviceInfo>& cameras) {
    cameraCombo_->clear();
    if (cameras.isEmpty()) {
        cameraCombo_->addItem(QStringLiteral("No camera found"), QString());
        cameraCombo_->setEnabled(false);
    } else {
        cameraCombo_->setEnabled(true);
        for (const auto& cam : cameras) {
            cameraCombo_->addItem(QStringLiteral("%1 (%2)").arg(cam.model, cam.port), cam.port);
        }
    }
}

void MainWindow::onStateChanged(ConnectionState state) {
    updateConnectionUi(state);
}

void MainWindow::onLiveViewStateChanged(bool active) {
    liveViewWidget_->setLiveViewActive(active);
    liveViewBtn_->setText(liveViewWidget_->isShowingCapturedImage()
        ? QStringLiteral("Return to Live View")
        : (active ? QStringLiteral("Stop Live View") : QStringLiteral("Start Live View")));
}

void MainWindow::onBusyStateChanged(bool busy) {
    Q_UNUSED(busy);
    updateActionButtons();
}

void MainWindow::onActiveDeviceChanged(const CameraDeviceInfo& device) {
    if (device.model.isEmpty()) {
        statusText_->setText(QStringLiteral("Disconnected"));
    } else {
        statusText_->setText(QStringLiteral("Connected: %1").arg(device.model));
    }
}

void MainWindow::onParametersUpdated(const QList<CameraParameter>& parameters) {
    if (parameters.isEmpty()) {
        exposureModeValue_->setText(QStringLiteral("-"));
        for (auto* combo : paramCombos_) {
            QSignalBlocker blocker(combo);
            combo->clear();
            combo->addItem(QStringLiteral("Unavailable"));
            combo->setEnabled(false);
        }
        return;
    }

    for (const auto& param : parameters) {
        if (param.key == QLatin1String("autoexposuremode")) {
            exposureModeValue_->setText(param.supported && !param.currentValue.isEmpty()
                                            ? param.currentValue
                                            : QStringLiteral("-"));
            continue;
        }

        auto it = paramCombos_.find(param.key);
        if (it == paramCombos_.end()) {
            continue;
        }
        QComboBox* combo = it.value();
        QSignalBlocker blocker(combo);
        combo->clear();

        if (!param.supported || param.choices.isEmpty()) {
            combo->addItem(param.currentValue.isEmpty() ? QStringLiteral("Unavailable") : param.currentValue);
            combo->setEnabled(false);
            continue;
        }

        combo->addItems(param.choices);
        const int idx = combo->findText(param.currentValue);
        if (idx >= 0) {
            combo->setCurrentIndex(idx);
        }
        combo->setEnabled(!param.readOnly && sessionManager_->state() == ConnectionState::Connected);
    }
}

void MainWindow::onTransferProgressChanged(int percent, const QString& statusText) {
    transferProgressBar_->setValue(percent);
    transferStatusLabel_->setText(QStringLiteral("Transfer: %1").arg(statusText));
}

void MainWindow::onCaptureSaved(const QString& savedPath, const QImage& thumbnail) {
    const QString name = QFileInfo(savedPath).fileName();
    lastCaptureLabel_->setText(QStringLiteral("Last capture: %1").arg(name));
    thumbnailStrip_->addCapture(savedPath, thumbnail);
    updateStorageSpaceLabel();
}

void MainWindow::onCaptureSaveFailed(const QString& errorMessage) {
    lastCaptureLabel_->setText(QStringLiteral("Save failed: %1").arg(errorMessage));
    updateStorageSpaceLabel();
}

void MainWindow::updateStorageSpaceLabel() {
    const QString destDir = settingsService_->captureDirectory();
    QString probePath = destDir;
    while (!QFileInfo::exists(probePath)) {
        const QString parent = QFileInfo(probePath).dir().absolutePath();
        if (parent == probePath) {
            break;
        }
        probePath = parent;
    }

    const QStorageInfo storageInfo(probePath);
    if (!storageInfo.isValid() || storageInfo.bytesAvailable() < 0) {
        diskSpaceLabel_->setText(QStringLiteral("Free space: unknown"));
        diskSpaceLabel_->setStyleSheet(QStringLiteral("color: #9AA1AE;"));
        return;
    }

    const double gb = static_cast<double>(storageInfo.bytesAvailable()) / (1024.0 * 1024.0 * 1024.0);
    const bool lowSpace = storageInfo.bytesAvailable() < (500LL * 1024LL * 1024LL);
    diskSpaceLabel_->setText(QStringLiteral("Free space: %1 GB").arg(gb, 0, 'f', 1));
    diskSpaceLabel_->setStyleSheet(lowSpace
        ? QStringLiteral("color: #E04F33;")
        : QStringLiteral("color: #9AA1AE;"));
}

void MainWindow::onErrorOccurred(const QString& message) {
    if (sessionManager_->state() == ConnectionState::Error) {
        errorStateLabel_->setText(message);
    }
}

void MainWindow::onLogMessage(const QString& entry) {
    diagnosticLog_->appendPlainText(entry);
}

void MainWindow::updateConnectionUi(ConnectionState state) {
    switch (state) {
    case ConnectionState::Disconnected:
        statusDot_->setStyleSheet(QStringLiteral("background-color: #5F6673; border-radius: 5px;"));
        statusText_->setText(QStringLiteral("Disconnected"));
        connectBtn_->setText(QStringLiteral("Connect"));
        connectBtn_->setEnabled(true);
        detectBtn_->setEnabled(true);
        liveViewWidget_->clearFrame();
        previewStack_->setCurrentIndex(0);
        break;
    case ConnectionState::Connecting:
        statusDot_->setStyleSheet(QStringLiteral("background-color: #E04F33; border-radius: 5px;"));
        statusText_->setText(QStringLiteral("Connecting..."));
        connectBtn_->setText(QStringLiteral("Connecting..."));
        connectBtn_->setEnabled(false);
        detectBtn_->setEnabled(false);
        previewStack_->setCurrentIndex(1);
        break;
    case ConnectionState::Error:
        statusDot_->setStyleSheet(QStringLiteral("background-color: #E04F33; border-radius: 5px;"));
        statusText_->setText(QStringLiteral("Error"));
        connectBtn_->setText(QStringLiteral("Retry Connect"));
        connectBtn_->setEnabled(true);
        detectBtn_->setEnabled(true);
        liveViewWidget_->clearFrame();
        previewStack_->setCurrentIndex(2);
        break;
    case ConnectionState::Connected:
        statusDot_->setStyleSheet(QStringLiteral("background-color: #3FA36C; border-radius: 5px;"));
        connectBtn_->setText(QStringLiteral("Disconnect"));
        connectBtn_->setEnabled(true);
        detectBtn_->setEnabled(false);
        previewStack_->setCurrentIndex(3);
        break;
    }
    updateActionButtons();
}

void MainWindow::updateActionButtons() {
    const bool connected = (sessionManager_->state() == ConnectionState::Connected);
    const bool busy = sessionManager_->isBusy();
    liveViewBtn_->setEnabled(connected && !busy);
    zoomCombo_->setEnabled(connected);
    magnifierBtn_->setEnabled(connected);
    fullscreenBtn_->setEnabled(connected);
    shutterBtn_->setEnabled(connected && !busy);
    autofocusBtn_->setEnabled(connected && !busy);
    refreshParamsBtn_->setEnabled(connected && !busy);
}

} // namespace orc
