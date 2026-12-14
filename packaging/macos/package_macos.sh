#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
QT_PREFIX="${QT_PREFIX:-$HOME/Qt/6.8.3/macos}"
BUILD_DIR="${BUILD_DIR:-$ROOT_DIR/build-release}"
DIST_DIR="${DIST_DIR:-$ROOT_DIR/dist/macos}"

cmake -S "$ROOT_DIR" -B "$BUILD_DIR" -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_PREFIX_PATH="$QT_PREFIX"

cmake --build "$BUILD_DIR"
ctest --test-dir "$BUILD_DIR" --output-on-failure

rm -rf "$DIST_DIR"
mkdir -p "$DIST_DIR"
cp -R "$BUILD_DIR/open-remote-camera.app" "$DIST_DIR/Open Remote Camera.app"

if [[ -x "$QT_PREFIX/bin/macdeployqt" ]]; then
  "$QT_PREFIX/bin/macdeployqt" "$DIST_DIR/Open Remote Camera.app" -verbose=1
fi

codesign --force --deep --sign - "$DIST_DIR/Open Remote Camera.app"

echo "Packaged macOS bundle at: $DIST_DIR/Open Remote Camera.app"
