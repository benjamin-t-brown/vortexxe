#!/usr/bin/env bash
#
# Build (and optionally deploy) the PS Vita version of VORTEXXE.
#
# Usage:
#   ./scripts/vita-build.sh              # build sdl2w + VORTEXXE (eboot.bin + VORTEXXE.vpk)
#   ./scripts/vita-build.sh quick        # skip sdl2w rebuild
#   ./scripts/vita-build.sh --deploy     # build + FTP deploy + launch on Vita

set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
SRC_DIR="$PROJECT_DIR/src"
export VITASDK="${VITASDK:-/c/progs/vitasdk}"
export PATH="$VITASDK/bin:/ucrt64/bin:/usr/bin:$PATH"

VITA_IP="${VITA_IP:-192.168.0.148}"
TITLE_ID="VSDK00017"

echo "=== PS Vita Build for VORTEXXE ==="
cd "$SRC_DIR"

if [[ "$1" != "quick" ]]; then
  echo "--- Building sdl2w for PS Vita ---"
  make sdl2w_vita
  echo ""
fi

echo "--- Building VORTEXXE for PS Vita ---"
cmake -S "$SRC_DIR" -B "$PROJECT_DIR/build-vita" -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="C:/progs/vitasdk/share/vita.toolchain.cmake"
cmake --build "$PROJECT_DIR/build-vita"

echo ""
echo "=== Build complete ==="
ls -lh "$PROJECT_DIR/build-vita/eboot.bin" "$PROJECT_DIR/build-vita/VORTEXXE.vpk"

if [[ "$1" == "--deploy" || "$2" == "--deploy" ]]; then
  echo ""
  echo "--- Deploying eboot.bin to $VITA_IP ($TITLE_ID) ---"
  curl -s -T "$PROJECT_DIR/build-vita/eboot.bin" "ftp://$VITA_IP:1337/ux0:/app/$TITLE_ID/eboot.bin"
  echo "launch $TITLE_ID" | nc -w 2 "$VITA_IP" 1338 2>/dev/null || true
fi
