#!/bin/bash

set -euo pipefail

export FOOYIN_DIR=$PWD
export SDKROOT=$(xcrun --sdk macosx --show-sdk-path)
brew_opt="$(brew --prefix)/opt"
icu="${ICU_ROOT:-$(brew --prefix icu4c 2>/dev/null || brew --prefix icu4c@78)}"
qt="${QT_ROOT:-$brew_opt/qt}"

export CC="${CC:-$brew_opt/llvm/bin/clang}"
export CXX="${CXX:-$brew_opt/llvm/bin/clang++}"
export PATH="$brew_opt/bison/bin:$brew_opt/flex/bin:$PATH"
export CMAKE_PREFIX_PATH="$qt;$icu"
export PKG_CONFIG_PATH="$brew_opt/libarchive/lib/pkgconfig:${PKG_CONFIG_PATH:-}"
export ICU_ROOT="$icu"
export QT_ROOT="$qt"

BUILD_CCACHE="${BUILD_CCACHE:-ON}"
BUILD_PCH="${BUILD_PCH:-OFF}"

cmake -S "$FOOYIN_DIR" \
  -G Ninja \
  -B build \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_DEPLOYMENT_TARGET=14.0 \
  -DCMAKE_OSX_SYSROOT="$SDKROOT" \
  -DCMAKE_PREFIX_PATH="$qt;$icu" \
  -DICU_ROOT="$icu" \
  -DCMAKE_CXX_FLAGS="-fexperimental-library -isystem $brew_opt/sdl2/include" \
  -DTAGLIB_INCLUDE_DIRS:STRING="$brew_opt/taglib/include;$brew_opt/taglib/include/taglib" \
  -DFETCH_PROJECTM=ON \
  -DENABLE_SYSTEM_GLM=ON \
  -DBUILD_CCACHE="$BUILD_CCACHE" \
  -DBUILD_PCH="$BUILD_PCH"

cmake --build build
if [ "$BUILD_CCACHE" = "ON" ]; then
  ccache --show-stats || true
fi

BUILD_DIR="$FOOYIN_DIR/build" OUTPUT_DIR="$FOOYIN_DIR/dmg" ./ci/macos-preview-package.sh
