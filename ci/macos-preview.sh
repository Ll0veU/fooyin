#!/bin/bash
set -euo pipefail

cd "$(dirname "$0")/.."
build="$PWD/build-macos-preview"
brew_opt="$(brew --prefix)/opt"
icu="${ICU_ROOT:-$brew_opt/icu4c}"
qt="${QT_ROOT:-$brew_opt/qt}"
export SDKROOT="$(xcrun --sdk macosx --show-sdk-path)"
export PATH="$brew_opt/bison/bin:$brew_opt/flex/bin:$PATH"
export PKG_CONFIG_PATH="$brew_opt/libarchive/lib/pkgconfig:${PKG_CONFIG_PATH:-}"
export CC="${CC:-$brew_opt/llvm/bin/clang}"
export CXX="${CXX:-$brew_opt/llvm/bin/clang++}"

for dep in taglib sdl2 libarchive ffmpeg; do
    if [[ ! -d "$brew_opt/$dep/include" ]]; then
        echo "Missing Homebrew dependency: $dep" >&2
        exit 1
    fi
done

cmake -S . -B "$build" -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_OSX_SYSROOT="$SDKROOT" -DCMAKE_OSX_DEPLOYMENT_TARGET=14.0 \
    -DCMAKE_PREFIX_PATH="$qt;$icu" -DICU_ROOT="$icu" -DBUILD_PCH=ON \
    -DCMAKE_CXX_FLAGS="-fexperimental-library -isystem $brew_opt/sdl2/include" \
    -DTAGLIB_INCLUDE_DIRS:STRING="$brew_opt/taglib/include;$brew_opt/taglib/include/taglib" \
    "$@"
cmake --build "$build" --parallel "${CMAKE_BUILD_PARALLEL_LEVEL:-4}"
