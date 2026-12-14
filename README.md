# Open Remote Camera

Open-source cross-platform desktop application for USB-tethered remote camera shooting with a Live View-first dark instrument interface.

## Platform & Hardware Validation Status

| Platform | Minimum Version | Build Status | Real Camera Status |
|----------|-----------------|--------------|--------------------|
| macOS | Ventura 13 | Verified (Qt 6.8.3, libgphoto2 2.5.34) | Tested with Canon EOS 60D |
| Windows | Windows 10 | Packaging script provided | Not yet tested |
| Linux | Ubuntu 24.04 LTS | Packaging script provided | Not yet tested |

See [docs/CAMERA_COMPATIBILITY.md](docs/CAMERA_COMPATIBILITY.md) for camera-specific capability notes.

## Features (MVP)
- USB camera detection and serialized session lifecycle (`libgphoto2`)
- Live View-first preview with aspect ratio preservation, zoom (`Fit`, `50%`, `100%`, `200%`), panning, software Focus Loupe (`2.5x`), and fullscreen mode
- Camera controls: Shutter release, Autofocus, ISO, Shutter Speed, Aperture, White Balance, Focus Mode (unsupported or read-only controls are disabled)
- Safe photo transfer and storage: collision-safe naming (`_1`, `_2`), live disk space check, transfer progress bar, and recent-captures thumbnail strip

## Keyboard Shortcuts
- `F5`: Detect cameras
- `L`: Start / Stop Live View
- `S`: Trigger shutter release
- `M`: Toggle Focus Loupe (2.5x preview)
- `0` / `1` / `2` / `3`: Preview zoom (`Fit` / `50%` / `100%` / `200%`)
- `C`: Show / Hide control rail
- `F11` (or double-click preview): Toggle fullscreen
- `Esc`: Exit fullscreen

## Building from Source

### macOS (Ventura 13+)
1. Install `libgphoto2` and `pkg-config`:
   ```bash
   brew install libgphoto2 pkg-config
   ```
2. Install Qt 6.8.3 (e.g. to `~/Qt/6.8.3/macos`).
3. Configure, build, and test:
   ```bash
   cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=~/Qt/6.8.3/macos
   cmake --build build
   ctest --test-dir build --output-on-failure
   ```
4. Package `.app` bundle and `.dmg`:
   ```bash
   ./packaging/macos/package_macos.sh
   ```

### Ubuntu 24.04 LTS
1. Install dependencies:
   ```bash
   sudo apt update && sudo apt install -y build-essential cmake ninja-build pkg-config qt6-base-dev libgphoto2-dev
   ```
2. Run `./packaging/linux/build_linux.sh`.

### Windows 10
See `packaging/windows/build_windows.ps1` (requires Qt 6, CMake, and `libgphoto2` built via MSYS2/MinGW or vcpkg).

## USB Troubleshooting
- **macOS (`Could not claim the USB device` / `-53`):** macOS runs `/usr/libexec/ptpcamerad` when a camera is connected. The backend automatically releases `ptpcamerad` on `-53` and retries once; if needed, run `killall -9 ptpcamerad`.
- **Linux:** Ensure your user has USB permissions via `udev` rules for `libgphoto2` (usually provided by `libgphoto2-6` / `udev` packages).

## License
Apache License 2.0. See [LICENSE](LICENSE) and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
