#!/usr/bin/env bash
#
# Build the WASM version of VORTEXXE from MSYS2 bash.
#
# Usage:
#   ./scripts/wasm-build.sh          # full build (sdl2w + project)
#   ./scripts/wasm-build.sh quick    # skip sdl2w rebuild
#   ./scripts/wasm-build.sh clean    # clean and rebuild everything

set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
SRC_DIR="$PROJECT_DIR/src"
EMSDK_DIR="${EMSDK:-/c/progs/emsdk}"

export PATH="$EMSDK_DIR:$EMSDK_DIR/upstream/emscripten:$PATH"
export EMSDK="$EMSDK_DIR"
export EM_CONFIG="C:/progs/emsdk/.emscripten"
if [[ -d "/c/progs/emsdk/python" ]]; then
  PY_EXE=$(find /c/progs/emsdk/python -maxdepth 2 -name python.exe 2>/dev/null | head -1)
  if [[ -n "$PY_EXE" ]]; then
    export EMSDK_PYTHON="$(cygpath -m "$PY_EXE")"
  fi
fi

# Clang needs a Windows-format TEMP path, not MSYS2's /tmp
if [[ "$TEMP" == /tmp* ]] || [[ -z "$TEMP" ]]; then
  export TEMP="$(cygpath -w "$USERPROFILE" 2>/dev/null)/AppData/Local/Temp"
  export TMP="$TEMP"
fi

echo "=== WASM Build for VORTEXXE ==="
echo "Emscripten: $(em++ --version 2>&1 | head -1)"
echo ""

cd "$SRC_DIR"

if [[ "$1" == "clean" ]]; then
  echo "--- Cleaning ---"
  make clean
  echo ""
fi

if [[ "$1" != "quick" ]]; then
  echo "--- Building sdl2w for WASM ---"
  make sdl2w_wasm
  echo ""
fi

echo "--- Building VORTEXXE for WASM ---"
rm -f main.o LibHTML.o game/GameManager.o client/Render.o client/Ui.o client/ProgressBar.o lib/hiscore/hiscore.o
make TARGET=wasm VORTEXXE -j8

echo ""
echo "--- Copying output to web/ ---"
mv VORTEXXE.js "$PROJECT_DIR/web/"
mv VORTEXXE.data "$PROJECT_DIR/web/"
mv VORTEXXE.wasm "$PROJECT_DIR/web/"

echo ""
echo "=== Build complete ==="
ls -la "$PROJECT_DIR/web/VORTEXXE."*
