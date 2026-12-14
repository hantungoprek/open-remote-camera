# Camera Compatibility & Phase 0 Validation

## Reference Camera
- **Model:** Canon EOS 60D
- **Firmware:** 3-1.1.2
- **Backend:** `libgphoto2` 2.5.34 (`gphoto2` 2.5.32)

## Host Environment Validated
- **OS:** macOS 13 (Ventura)
- **Qt Version:** Qt 6.8.3 (`/Users/hantungoprek/Qt/6.8.3/macos`)
- **Build Tools:** CMake 4.4.2, Ninja, Apple Clang

### macOS Notes
- macOS Ventura runs `/usr/libexec/ptpcamerad` (and `mscamerad-xpc` / `icdd`), which automatically claims USB PTP/MTP cameras on connection.
- Before `libgphoto2` can claim USB interface 0, `ptpcamerad` must be stopped (`killall -9 ptpcamerad`). Otherwise `libgphoto2` returns error `-53: Could not claim the USB device`.

## Verified Capabilities (Canon EOS 60D via USB)
- **Detection:** `Canon EOS 60D` detected on `usb:020,015`.
- **Live View (`--capture-preview`):** Returns baseline JPEG frames (`1056x704`, 3:2 aspect ratio, ~321 KB).
- **Shutter Release & Download (`--capture-image-and-download`):** Verified working. Captured and downloaded full-resolution JPEG (`5184x3456`, 6.0 MB, EXIF `Canon EOS 60D`) via `Internal RAM` (`/capt0000.jpg`). Note: when `capturetarget` is `Memory card`, ensure the app never auto-deletes files on the camera card.
- **Exposed Configs:**
  - `autoexposuremode` (RADIO: `P`, `TV`, `AV`, `Manual`, `Bulb`, `A_DEP`, `DEP`, `Custom`, `Lock`, `Green`, `Night Portrait`)
  - `iso` (RADIO: `Auto`, `100`, `125`, `160`, `200`, `250`, `320`, `400`, `500`, `640`, `800`, ...)
  - `shutterspeed` (RADIO: `auto` when dial is in `P`; stepped values available in `TV` / `Manual`)
  - `aperture` (RADIO: `implicit auto` when dial is in `P`; stepped values available in `AV` / `Manual`)
  - `whitebalance` (RADIO: `Auto`, `Daylight`, `Shadow`, `Cloudy`, `Tungsten`, `Fluorescent`, `Flash`, `Manual`, `Color Temperature`)
  - `focusmode` (RADIO: `One Shot`, `AI Focus`, `AI Servo`, `Manual`)
  - `autofocusdrive` (TOGGLE)
  - `manualfocusdrive` (RADIO: `Near 1`, `Near 2`, `Near 3`, `None`, `Far 1`, `Far 2`, `Far 3`)
  - `eoszoom` / `eoszoomposition` (TEXT)
  - `capturetarget` (RADIO: `Internal RAM`, `Memory card`)
  - `eosremoterelease` (RADIO: `None`, `Press Half AF`, `Press Full AF`, `Press Half MF`, `Press Full MF`, `Release Half`, `Release Full`, `Release`)

## Remaining Phase 0 Checks (when ready)
- Verify read/write parameter changes in `Manual` / `AV` / `TV` dial modes.
- Validate Windows 10 and Ubuntu 24.04 LTS targets in Phase 5.
