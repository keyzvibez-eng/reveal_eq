#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
BUILD_DIR="${BUILD_DIR:-$ROOT/build}"
CONFIG="${CONFIG:-Release}"
ARCH="${CMAKE_OSX_ARCHITECTURES:-x86_64}"
STAGE="$BUILD_DIR/pkg-root"
OUT="$BUILD_DIR/REVOL-EQ-macOS-Intel.pkg"

cmake -S "$ROOT" -B "$BUILD_DIR" \
  -DCMAKE_BUILD_TYPE="$CONFIG" \
  -DCMAKE_OSX_ARCHITECTURES="$ARCH" \
  -DCMAKE_OSX_DEPLOYMENT_TARGET="11.0"
cmake --build "$BUILD_DIR" --config "$CONFIG" --parallel 2

VST3="$BUILD_DIR/REVOL_EQ_artefacts/$CONFIG/VST3/REVOL EQ.vst3"
AU="$BUILD_DIR/REVOL_EQ_artefacts/$CONFIG/AU/REVOL EQ.component"
[[ -d "$VST3" ]] || { echo "VST3 bundle not found: $VST3" >&2; exit 1; }
[[ -d "$AU" ]] || { echo "Audio Unit bundle not found: $AU" >&2; exit 1; }

rm -rf "$STAGE"
mkdir -p "$STAGE/Library/Audio/Plug-Ins/VST3" "$STAGE/Library/Audio/Plug-Ins/Components"
cp -R "$VST3" "$STAGE/Library/Audio/Plug-Ins/VST3/"
cp -R "$AU" "$STAGE/Library/Audio/Plug-Ins/Components/"

pkgbuild \
  --root "$STAGE" \
  --identifier "com.keyzvibez.revoleq.pkg" \
  --version "0.1.0" \
  --install-location "/" \
  "$OUT"

echo "Created installer: $OUT"
