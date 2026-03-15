#!/usr/bin/env bash
set -euo pipefail

# Run from either the outer workspace folder or the project folder.
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$SCRIPT_DIR/ImageSteganography-master"

if [[ ! -f "$PROJECT_DIR/main.cpp" ]]; then
  PROJECT_DIR="$SCRIPT_DIR"
fi

if [[ ! -f "$PROJECT_DIR/main.cpp" ]]; then
  echo "Error: Could not find main.cpp."
  echo "Run this script from the workspace root or project root."
  exit 1
fi

BUILD_CMD='g++ -o steg_app main.cpp src/*.cpp -O2 -Dcimg_display=0 -Dcimg_use_png -lpthread -lpng -lz'

ACTION="${1:-gui}"

case "$ACTION" in
  build)
    echo "[demo] Building in: $PROJECT_DIR"
    cd "$PROJECT_DIR"
    eval "$BUILD_CMD"
    echo "[demo] Build complete: ./steg_app"
    ;;
  run)
    echo "[demo] Building and running in: $PROJECT_DIR"
    cd "$PROJECT_DIR"
    eval "$BUILD_CMD"
    ./steg_app
    ;;
  gui)
    echo "[demo] Building and running GUI in: $PROJECT_DIR"
    cd "$PROJECT_DIR"
    if [[ ! -f "steg_app" && ! -f "steg_app.exe" ]]; then
       echo "[demo] Binary missing, compiling first..."
       eval "$BUILD_CMD"
    fi
    python gui.py
    ;;
  clean)
    echo "[demo] Cleaning build output in: $PROJECT_DIR"
    cd "$PROJECT_DIR"
    rm -f steg_app steg_app.exe
    ;;
  *)
    echo "Usage: ./demo.sh [gui|build|run|clean]"
    exit 1
    ;;
esac
