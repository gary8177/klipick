#!/usr/bin/env bash
# Install klipick for the current user and configure autostart + Klipper.
set -euo pipefail

here="$(cd "$(dirname "$0")" && pwd)"
bin_dir="$HOME/.local/bin"
bin="$bin_dir/klipick"

if [[ ! -x "$here/klipick" ]]; then
    "$here/build.sh"
fi
install -Dm755 "$here/klipick" "$bin"

# Start automatically after logging into Plasma.
autostart="$HOME/.config/autostart/klipick.desktop"
mkdir -p "$(dirname "$autostart")"
cat > "$autostart" <<EOF
[Desktop Entry]
Type=Application
Name=KlipPick
Comment=F1 区域截图到剪贴板，Ctrl+·（反引号键）显示剪贴板历史
Exec=$bin
Icon=spectacle
Terminal=false
X-KDE-autostart-after=panel
X-GNOME-Autostart-enabled=true
EOF

# Klipper (Plasma's built-in clipboard manager): larger history, save images, persist across sessions.
if command -v kwriteconfig6 >/dev/null 2>&1; then
    kwriteconfig6 --file klipperrc --group General --key MaxClipItems 200
    kwriteconfig6 --file klipperrc --group General --key SaveImages true
    kwriteconfig6 --file klipperrc --group General --key KeepClipboardContents true
fi
if command -v qdbus6 >/dev/null 2>&1; then
    qdbus6 org.kde.klipper /klipper org.kde.klipper.klipper.reloadConfig >/dev/null 2>&1 || true
fi

# Restart the helper process in the current session.
pkill -x klipick 2>/dev/null || true
setsid "$bin" >/dev/null 2>&1 </dev/null &
disown 2>/dev/null || true

echo "Installed: F1 = region screenshot to clipboard, Ctrl+· = clipboard history"
echo "Change the shortcuts in System Settings > Keyboard > Shortcuts > KlipPick."
