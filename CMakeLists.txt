cmake_minimum_required(VERSION 3.21)

project(OpenRemoteCamera VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Test)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GPHOTO2 REQUIRED IMPORTED_TARGET libgphoto2)

add_library(orc_core STATIC
    src/camera/interfaces/CameraTypes.h
    src/camera/interfaces/ICameraBackend.h
    src/camera/backends/gphoto2/GPhoto2Backend.h
    src/camera/backends/gphoto2/GPhoto2Backend.cpp
    src/storage/StorageService.h
    src/storage/StorageService.cpp
    src/settings/SettingsService.h
    src/settings/SettingsService.cpp
    src/application/CameraSessionManager.h
    src/application/CameraSessionManager.cpp
    src/ui/LiveViewWidget.h
    src/ui/LiveViewWidget.cpp
    src/ui/ThumbnailStripWidget.h
    src/ui/ThumbnailStripWidget.cpp
    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
)

target_include_directories(orc_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(orc_core PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    PkgConfig::GPHOTO2
)

add_executable(open-remote-camera WIN32 MACOSX_BUNDLE
    src/app/main.cpp
)

set_target_properties(open-remote-camera PROPERTIES
    MACOSX_BUNDLE_BUNDLE_NAME "Open Remote Camera"
    MACOSX_BUNDLE_GUI_IDENTIFIER "org.openremotecamera.app"
    MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
    MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
)

target_link_libraries(open-remote-camera PRIVATE orc_core)

include(GNUInstallDirs)
install(TARGETS open-remote-camera
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

enable_testing()

add_executable(orc_unit_tests
    tests/unit/TestPhase1Core.cpp
)

target_link_libraries(orc_unit_tests PRIVATE
    orc_core
    Qt6::Test
)

add_test(NAME orc_unit_tests COMMAND orc_unit_tests)

add_executable(orc_phase2_tests
    tests/unit/TestPhase2LiveView.cpp
)

target_link_libraries(orc_phase2_tests PRIVATE
    orc_core
    Qt6::Test
)

add_test(NAME orc_phase2_tests COMMAND orc_phase2_tests)

add_executable(orc_phase3_tests
    tests/unit/TestPhase3StorageTransfer.cpp
)

target_link_libraries(orc_phase3_tests PRIVATE
    orc_core
    Qt6::Test
)

add_test(NAME orc_phase3_tests COMMAND orc_phase3_tests)

add_executable(orc_phase4_tests
    tests/unit/TestPhase4UiRefinement.cpp
)

target_link_libraries(orc_phase4_tests PRIVATE
    orc_core
    Qt6::Test
)

add_test(NAME orc_phase4_tests COMMAND orc_phase4_tests)
