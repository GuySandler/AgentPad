#!/usr/bin/env bash
#
# Copy this keyboard into a QMK tree and build the default keymap.
#
#   ./build.sh              # build hackpad_default.uf2
#   QMK_HOME=~/src/qmk ./build.sh
#   ./build.sh flash        # build, then try to flash with picotool/dfu
#
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
QMK_HOME="${QMK_HOME:-$HOME/qmk_firmware}"
KEYBOARD="hackpad"
TARGET="${1:-}"

if [ ! -d "$QMK_HOME/keyboards" ]; then
    echo "error: no QMK tree at $QMK_HOME (set QMK_HOME=/path/to/qmk_firmware)" >&2
    exit 1
fi

DEST="$QMK_HOME/keyboards/$KEYBOARD"
mkdir -p "$DEST"

if command -v rsync >/dev/null 2>&1; then
    rsync -a --delete --exclude '*.uf2' --exclude 'build/' --exclude '.history' "$HERE/" "$DEST/"
else
    rm -rf "${DEST:?}"/*
    cp -r "$HERE"/* "$DEST"/
fi

cd "$QMK_HOME"
if [ "$TARGET" = "flash" ]; then
    make "$KEYBOARD:default:flash"
else
    make "$KEYBOARD:default"
fi

echo
echo "Built: $QMK_HOME/.build/${KEYBOARD}_default.uf2"
