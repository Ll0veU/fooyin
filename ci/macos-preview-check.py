import os
import plistlib
import re
import shutil
import subprocess
import sys
from pathlib import Path


app_path = Path(sys.argv[1]).resolve()
contents = app_path / 'Contents'
frameworks = contents / 'Frameworks'
executable = contents / 'MacOS' / 'fooyin'
brew_prefix = Path(subprocess.check_output(['brew', '--prefix'], text=True).strip())
brew = brew_prefix / 'opt'
qt = Path(os.environ.get('QT_ROOT', brew / 'qt'))
icu_env = os.environ.get('ICU_ROOT')
if icu_env:
    icu = Path(icu_env)
elif (brew / 'icu4c').exists():
    icu = brew / 'icu4c'
else:
    icu = next(iter(sorted(brew.glob('icu4c@*'), reverse=True)), brew / 'icu4c')

for plugin in ('platforminputcontexts/libqtvirtualkeyboardplugin.dylib', 'imageformats/libqpdf.dylib'):
    (contents / 'PlugIns' / plugin).unlink(missing_ok=True)


def list_binaries():
    found = [executable, *frameworks.glob('*.framework/Versions/A/Qt*')]
    found += [path for path in contents.rglob('*') if path.suffix in ('.so', '.dylib') and not path.is_symlink()]
    return sorted(set(found))


def parse_otool_blocks(output):
    for block in re.split(r'(?m)^(?=/.*:$)', output):
        if block:
            name, body = block.split(':\n', 1)
            yield Path(name), body


def dependencies(binary):
    output = subprocess.check_output(['otool', '-L', binary], text=True)
    return re.findall(r'^\s+(.+?) \(compatibility version', output, re.MULTILINE)


def all_dependencies(binaries):
    output = subprocess.check_output(['otool', '-L', *binaries], text=True)
    result = {}
    for binary, body in parse_otool_blocks(output):
        result[binary] = re.findall(r'^\s+(.+?) \(compatibility version', body, re.MULTILINE)
    return result


def find_brew_dylib(name):
    candidates = [
        icu / 'lib' / name,
        brew / 'jpeg-xl/lib' / name,
        brew_prefix / 'lib' / name,
    ]
    for candidate in candidates:
        if candidate.exists():
            return candidate
    for candidate in brew.glob(f'*/lib/{name}'):
        if candidate.exists():
            return candidate
    return None


def copy_framework(framework_name):
    dest = frameworks / framework_name
    if dest.exists():
        return False
    source = qt / 'lib' / framework_name
    if not source.exists():
        return False
    shutil.copytree(source, dest, symlinks=True, ignore=shutil.ignore_patterns('Headers', '_CodeSignature', '*.prl'))
    stem = framework_name.removesuffix('.framework')
    relocate(dest / 'Versions/A' / stem)
    return True


def ensure_dylib(source, name):
    dest = frameworks / name
    if dest.exists():
        return False
    if name.startswith('libicudata.'):
        unversioned = icu / 'lib/libicudata.dylib'
        bundled_unversioned = frameworks / 'libicudata.dylib'
        if unversioned.exists() and bundled_unversioned.exists() and source.samefile(unversioned):
            dest.symlink_to('libicudata.dylib')
            return True
    shutil.copyfile(source, dest)
    relocate(dest)
    return True


def relocate(binary):
    binary.chmod(0o755)
    args = ['install_name_tool']
    if frameworks in binary.parents:
        args.extend(['-id', '@rpath/' + str(binary.relative_to(frameworks))])
    changed = False
    dep_list = dependencies(binary)
    for path in (dep_list if binary == executable else dep_list[1:]):
        if path.startswith(str(brew_prefix) + '/'):
            source = Path(path)
            ensure_dylib(source, source.name)
            args.extend(['-change', path, '@rpath/' + source.name])
            changed = True
    if len(args) > 1 and (frameworks in binary.parents or changed):
        subprocess.run([*args, binary], check=True)


# Fixpoint pass: bundle any remaining Homebrew dylibs, missing Qt frameworks, or unresolved @rpath/@loader_path libs
while True:
    added = False
    deps_map = all_dependencies(list_binaries())
    for binary, deps in deps_map.items():
        needs_relocate = False
        for path in (deps if binary == executable else deps[1:]):
            if path.startswith(str(brew_prefix) + '/'):
                source = Path(path)
                if ensure_dylib(source, source.name):
                    added = True
                needs_relocate = True
                continue
            fw_match = re.search(r'(Qt[^/]+\.framework)/', path)
            if fw_match:
                if copy_framework(fw_match.group(1)):
                    added = True
                continue
            if path.startswith('@rpath/'):
                rel = path.removeprefix('@rpath/')
                target = frameworks / rel
                if not target.exists() and '/' not in rel:
                    source = find_brew_dylib(rel)
                    if source and ensure_dylib(source, rel):
                        added = True
            elif path.startswith('@loader_path/'):
                rel = path.removeprefix('@loader_path/')
                target = (binary.parent / rel).resolve()
                if not target.exists() and target.parent == frameworks:
                    source = find_brew_dylib(target.name)
                    if source and ensure_dylib(source, target.name):
                        added = True
        if needs_relocate:
            relocate(binary)
    if not added:
        break

binaries = list_binaries()


def load_commands():
    output = subprocess.check_output(['otool', '-l', *binaries], text=True)
    yield from parse_otool_blocks(output)


for binary, commands in load_commands():
    paths = re.findall(r'cmd LC_RPATH\s+cmdsize \d+\s+path (/.*?) \(offset', commands)
    if paths:
        args = [arg for path in paths for arg in ('-delete_rpath', path)]
        subprocess.run(['install_name_tool', *args, binary], check=True)

info = contents / 'Info.plist'
declared = plistlib.loads(info.read_bytes())['LSMinimumSystemVersion']
minimum = tuple(map(int, declared.split('.')))
for binary, commands in load_commands():
    versions = re.findall(r'\bminos ([\d.]+)', commands)
    versions += re.findall(r'cmd LC_VERSION_MIN_MACOSX\s+cmdsize \d+\s+version ([\d.]+)', commands)
    for version in versions:
        required = tuple(map(int, version.split('.')))
        if required > minimum:
            print(f'{binary.name} requires macOS {version}')
            minimum = required
    for library in re.findall(r'\bname (.*?) \(offset', commands):
        if library.startswith(('/usr/lib/', '/System/Library/')):
            continue
        target = library.replace('@loader_path', str(binary.parent)).replace('@executable_path', str(executable.parent))
        target = Path(target.replace('@rpath', str(frameworks))).resolve()
        if contents not in target.parents or not target.is_file():
            sys.exit(f'{binary.name}: unresolved external dependency {library}')

effective = '.'.join(map(str, minimum))
if effective != declared:
    subprocess.run(['plutil', '-replace', 'LSMinimumSystemVersion', '-string', effective, info], check=True)
print(f'Checked {len(binaries)} bundled binaries. Minimum macOS: {effective}')
