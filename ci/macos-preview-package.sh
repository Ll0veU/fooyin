#!/bin/bash
set -euo pipefail

cd "$(dirname "$0")/.."
build="$PWD/build-macos-preview"
stage=$(mktemp -d "$build/stage.XXXXXX")
app="$stage/fooyin.app"
cmake --install "$build" --prefix "$stage" --component fooyin
python3 ci/macos-preview-check.py "$app"
codesign --force --deep --sign - "$app"
codesign --verify --deep --strict "$app"
env -i HOME="$HOME" PATH=/usr/bin:/bin "$app/Contents/MacOS/fooyin" --version
ln -s /Applications "$stage/Applications"
hdiutil create -volname 'fooyin preview' -srcfolder "$stage" -format UDZO \
    -fs APFS "$stage.dmg"
hdiutil verify "$stage.dmg"
echo "Preview: $stage.dmg"
