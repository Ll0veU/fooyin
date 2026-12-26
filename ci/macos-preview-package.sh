#!/bin/bash
set -euo pipefail

cd "$(dirname "$0")/.."
build="${BUILD_DIR:-$PWD/build-macos-preview}"
out_dir="${OUTPUT_DIR:-$build}"
volume_name="${DMG_VOLUME_NAME:-fooyin}"
mkdir -p "$out_dir"

stage=$(mktemp -d "$build/stage.XXXXXX")
cleanup() {
    if [[ "${KEEP_STAGE:-0}" != "1" ]]; then
        rm -rf "$stage"
    fi
}
trap cleanup EXIT

app="$stage/fooyin.app"
log_file="$out_dir/bundle-check.log"
: > "$log_file"

cmake --install "$build" --prefix "$stage" --component fooyin
python3 ci/macos-preview-check.py "$app" | tee -a "$log_file"

codesign --force --deep --sign - "$app" 2>&1 | tee -a "$log_file"
codesign --verify --deep --strict "$app" 2>&1 | tee -a "$log_file"
codesign --display -dvvv "$app" 2>&1 | tee -a "$log_file"

version_output="$(env -i HOME="$HOME" PATH=/usr/bin:/bin "$app/Contents/MacOS/fooyin" --version)"
echo "Clean-env version check: $version_output" | tee -a "$log_file"

if compgen -G "$app/Contents/Frameworks/libSDL2*.dylib" > /dev/null; then
    py_bin="$(command -v python3)"
    env -i HOME="$HOME" PATH=/usr/bin:/bin "$py_bin" - "$app" <<'PY'
import ctypes, sys
from pathlib import Path
for lib in sorted((Path(sys.argv[1]) / 'Contents' / 'Frameworks').glob('libSDL2*.dylib')):
    if not lib.is_symlink():
        ctypes.CDLL(str(lib))
PY
    echo "Clean-env SDL2 runtime load check: OK" | tee -a "$log_file"
fi

plist="$app/Contents/Info.plist"
app_version="$(awk '/^fooyin /{print $2; exit}' <<< "$version_output")"
if [[ -z "$app_version" ]]; then
    app_version="$(/usr/libexec/PlistBuddy -c 'Print :CFBundleShortVersionString' "$plist")"
fi
min_macos="$(/usr/libexec/PlistBuddy -c 'Print :LSMinimumSystemVersion' "$plist")"
min_tag="$(printf '%s' "$min_macos" | sed -E 's/(\.0)+$//')"
arch="$(lipo -archs "$app/Contents/MacOS/fooyin" | tr ' ' '-')"

{
    echo "Bundled plugins:"
    ls -1 "$app/Contents/PlugIns" | grep '^fyplugin_' || true
} | tee -a "$log_file"

dmg_name="fooyin-${app_version}-macos${min_tag}-${arch}.dmg"
dmg_path="$out_dir/$dmg_name"
rm -f "$dmg_path" "$dmg_path.sha256"

ln -s /Applications "$stage/Applications"
./cmake/macos-hdiutil-retry.sh create -volname "$volume_name" -srcfolder "$stage" -format UDZO \
    -fs APFS "$dmg_path"
hdiutil verify "$dmg_path" 2>&1 | tee -a "$log_file"

(
    cd "$out_dir"
    shasum -a 256 "$dmg_name" > "${dmg_name}.sha256"
)
echo "SHA-256: $(cat "${dmg_path}.sha256")" | tee -a "$log_file"
echo "Preview: $dmg_path"
