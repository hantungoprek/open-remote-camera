# Test Plan

## Automated Unit Tests (`ctest`)
1. `orc_unit_tests` (`tests/unit/TestPhase1Core.cpp`):
   - `StorageService` collision-safe naming and empty-buffer/invalid-path validation.
   - `CameraSessionManager` detection, connection, disconnect, and USB claim error reporting.
2. `orc_phase2_tests` (`tests/unit/TestPhase2LiveView.cpp`):
   - Live View frame streaming and clean stop.
   - Fatal preview error handling and `ConnectionState::Error` transition.
   - Parameter updates and shutter pause/resume around Live View.
3. `orc_phase3_tests` (`tests/unit/TestPhase3StorageTransfer.cpp`):
   - Async capture, progress signals, unique filename saving, and thumbnail generation.
   - Unwritable destination error handling.
   - `ThumbnailStripWidget` bounded history (max 50 items).
4. `orc_phase4_tests` (`tests/unit/TestPhase4UiRefinement.cpp`):
   - `LiveViewWidget` zoom modes (`Fit`, `50%`, `100%`, `200%`), Focus Loupe rendering, and double-click fullscreen signal.

## Manual Hardware Checklist (Canon EOS 60D)
- [ ] Camera connected before app launch
- [ ] Camera connected after app launch (Detect `F5`)
- [ ] Camera unplugged while Live View is active
- [ ] USB cable disconnected during photo transfer
- [ ] Camera powered off while app is running
- [ ] Live View stopped and restarted repeatedly
- [ ] Repeated shutter releases (`S` / Shutter button)
- [ ] Destination folder unwritable error handling
- [ ] Low disk space warning (`< 500 MB`)
- [ ] Clean app exit while camera is connected
- [ ] Fullscreen entry/exit (`F11`, double-click, `Esc`) and aspect ratio preservation
