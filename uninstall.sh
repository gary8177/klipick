#!/usr/bin/env bash
# Uninstall klipick for the current user.
set -euo pipefail

pkill -x klipick 2>/dev/null || true
rm -f "$HOME/.config/autostart/klipick.desktop"
rm -f "$HOME/.local/bin/klipick"

if command -v kwriteconfig6 >/dev/null 2>&1; then
    kwriteconfig6 --file kglobalshortcutsrc --group klipick --key ScreenshotRegion --delete || true
    kwriteconfig6 --file kglobalshortcutsrc --group klipick --key ClipboardHistory --delete || true
fi

echo "Removed klipick."
echo "Klipper settings in ~/.config/klipperrc were left untouched."
