#!/usr/bin/env bash
# Build klipick.
# Requirements: g++, pkg-config, Qt6 (Core/Gui/Widgets/DBus), KF6 GlobalAccel headers.
set -euo pipefail
cd "$(dirname "$0")"

CXX="${CXX:-g++}"

"$CXX" -O2 -std=c++17 -fPIC -s \
    -ffile-prefix-map="$PWD"=. \
    -fdebug-prefix-map="$PWD"=. \
    -o klipick main.cpp \
    $(pkg-config --cflags --libs Qt6Widgets Qt6DBus Qt6Core Qt6Gui) \
    -I/usr/include/KF6/KGlobalAccel \
    -I/usr/include/KF6/KConfigCore \
    -I/usr/include/KF6/KConfigGui \
    -lKF6GlobalAccel

echo "Built: $(pwd)/klipick"
