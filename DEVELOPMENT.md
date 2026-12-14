# VortexXE — Development Guide

## Requirements

- CMake (>= 3.21) + Ninja
- GCC/Clang with C++23 support
- SDL2, SDL2_image, SDL2_ttf, SDL2_mixer, SDL2_gfx
- [sdl2w](https://github.com/benjamin-t-brown/sdl2w) (`main` branch — automatically fetched via CMake `FetchContent` if not already present at `./sdl2w`)

Optional targets:
- **WebAssembly:** Emscripten (`emsdk`)
- **PS Vita:** [VitaSDK](https://vitasdk.org/) (`sdl2`, `sdl2_image`, `sdl2_ttf`, `sdl2_mixer`, `sdl2_gfx`)
- **MiyooA30:** Docker

---

## Building with CMake Presets

This project uses a unified root `CMakeLists.txt` and `CMakePresets.json` with separate out-of-source build directories (`build/windows`, `build/wasm`, `build/vita`):

```bash
# Windows native (MSYS2 UCRT64)
cmake --preset windows
cmake --build --preset windows --target run

# PS Vita (outputs build/vita/eboot.bin and build/vita/VORTEXXE.vpk)
cmake --preset vita
cmake --build --preset vita
# Or build + FTP deploy + remote launch via VitaCompanion:
./scripts/vita-build.sh --deploy

# WebAssembly / Emscripten (outputs web/VORTEXXE.js, .wasm, .data)
./scripts/wasm-build.sh
```

On Linux/macOS, configure with standard CMake:

```bash
cmake -S . -B build/native -G Ninja
cmake --build build/native --target run
```

`CMAKE_EXPORT_COMPILE_COMMANDS` is enabled automatically (`build/<preset>/compile_commands.json`) for `clangd` / VS Code / Cursor.

---

## Platform Setup

### Ubuntu

```bash
apt install \
  build-essential \
  cmake \
  ninja-build \
  clangd-17 \
  clang-format \
  libsdl2-ttf-dev \
  libsdl2-image-dev \
  libsdl2-mixer-dev \
  libsdl2-gfx-dev -y
```

### macOS (Homebrew)

```bash
brew install cmake ninja gcc@13
brew install sdl2 sdl2_image sdl2_mixer sdl2_ttf sdl2_gfx
```

### Windows (MSYS2 UCRT64)

```bash
pacman -S base-devel \
  ucrt64/mingw-w64-x86_64-gcc \
  ucrt64/mingw-w64-x86_64-cmake \
  ucrt64/mingw-w64-x86_64-ninja \
  ucrt64/mingw-w64-x86_64-SDL2 \
  ucrt64/mingw-w64-x86_64-SDL2_image \
  ucrt64/mingw-w64-x86_64-SDL2_mixer \
  ucrt64/mingw-w64-x86_64-SDL2_ttf \
  ucrt64/mingw-w64-x86_64-SDL2_gfx
```

### Windows (Winget / WinLibs)

```powershell
# When installing WinLibs, this takes a bit of time with no feedback
irm https://git.learnjsthehardway.com/learn-code-the-hard-way/lcthw-windows-installers/raw/branch/master/base.ps1 -outfile base.ps1
powershell -executionpolicy bypass .\base.ps1

# Update path, then open a new shell
irm https://git.learnjsthehardway.com/learn-code-the-hard-way/lcthw-windows-installers/raw/branch/master/pathfixer.ps1 -outfile pathfixer.ps1
powershell -executionpolicy bypass .\pathfixer.ps1

# Install cpp tools
irm https://git.learnjsthehardway.com/learn-code-the-hard-way/lcthw-windows-installers/raw/branch/master/python.ps1 -outfile cpp.ps1
powershell -executionpolicy bypass .\cpp.ps1

# Install SDL2
powershell -executionpolicy bypass scripts\install_sdl.ps1
```

---

## Localization

Localization files live in `src/assets/translation.<lang>.txt` using `sdl2w`'s `[original]{translated}` format (e.g., `translation.en.txt`, `translation.la.txt`).

---

## PS Vita

Install [VitaSDK](https://vitasdk.org/) and the SDL2 packages via `vdpm`:

```bash
vdpm install sdl2 sdl2_image sdl2_mixer sdl2_ttf sdl2_gfx
```

Build `build/vita/eboot.bin` and `build/vita/VORTEXXE.vpk` (Title ID `VSDK00017`, bundling `src/assets/` and LiveArea icons/splash from `src/sce_sys/`):

```bash
cmake --preset vita
cmake --build --preset vita
```

To deploy `eboot.bin` over Wi-Fi and remote-launch using [VitaCompanion](https://github.com/devnoname120/vitacompanion):

```bash
VITA_IP=192.168.0.148 ./scripts/vita-build.sh --deploy
```

- Runtime logs and high scores are saved to `ux0:data/VORTEXXE/` (`output.log` and `hiscore.txt`).
- The 960×544 arcade bezel (`src/assets/vita_bezel.png`) can be regenerated via `python scripts/generate_vita_bezel.py`.
- LiveArea assets live in `src/sce_sys/` (must be 8-bit indexed PNGs).

---

## Emscripten (WebAssembly)

Install Emscripten:

```bash
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
```

Build the web version into `web/`:

```bash
./scripts/wasm-build.sh
```

### Iframe Control Label Overrides

When embedded in an iframe/host page that remaps controls, the host can override the labels shown on the in-game **Controls** menu screen in either of two ways (any empty/omitted field keeps the default):

1. **Before startup:** define `window.Lib.getControlLabels()` returning `{ turn, thrust, shoot, shield, weapon }` or set `window.VORTEXXE_CONTROLS = { ... }`.
2. **At runtime:** call the exported Emscripten function:
   ```js
   Module.ccall('setControlLabels', null,
     ['string', 'string', 'string', 'string', 'string'],
     ['A / D', 'W', 'J', 'K', 'S']);
   ```

If you hit SSL cert errors during Emscripten setup on Windows/MSYS2:

```bash
pip install certifi
# Find cert path: python3 -c "import certifi; print(certifi.where())"
export SSL_CERT_FILE=$(cygpath -u "<path-to-cacert.pem>")
```

---

## MiyooA30

This repo includes a Docker-based toolchain under `miyooa30-toolchain/` (based on [compiling for the Miyoo A30](https://www.hydrogen18.com/blog/compiling-for-the-miyoo-a30-sdl2.html)) targeting SpruceOS:

```bash
# Build the toolchain Docker container
./scripts/setup-miyooa30-toolchain.sh

# Build (from MSYS2)
cd scripts && ./miyooa30-build.sh

# Build (Linux/macOS)
docker run --rm -it --mount type=bind,source="$(pwd)/src",target=/workspace/src miyooa30-toolchain bash -c "cd /workspace/src && source ~/config.sh && make miyooa30"
```

Copy the binary and `assets/` folder onto the SD card root (not inside `Roms/PORTS`), and place `scripts/VortexXe.sh` in `Roms/PORTS`.
