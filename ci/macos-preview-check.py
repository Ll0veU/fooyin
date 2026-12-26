import os
import plistlib
import re
import shutil
import subprocess
import sys
from pathlib import Path


contents = Path(sys.argv[1]).resolve() / 'Contents'
frameworks = contents / 'Frameworks'
executable = contents / 'MacOS' / 'fooyin'
brew = Path(subprocess.check_output(['brew', '--prefix'], text=True).strip()) / 'opt'
qt = Path(os.environ.get('QT_ROOT', brew / 'qt'))
for plugin in ('platforminputcontexts/libqtvirtualkeyboardplugin.dylib', 'imageformats/libqpdf.dylib'):
    (contents / 'PlugIns' / plugin).unlink(missing_ok=True)


def dependencies(binary):
    output = subprocess.check_output(['otool', '-L', binary], text=True)
    return re.findall(r'^\s+(.+?) \(compatibility version', output, re.MULTILINE)


def relocate(binary):
    binary.chmod(0o755)
    args = ['install_name_tool', '-id', '@rpath/' + str(binary.relative_to(frameworks))]
    for path in dependencies(binary)[1:]:
        if path.startswith(str(brew) + '/'):
            dest = frameworks / Path(path).name
            if not dest.exists():
                shutil.copyfile(path, dest)
                relocate(dest)
            args.extend(['-change', path, '@rpath/' + dest.name])
    subprocess.run([*args, binary], check=True)


dbus = frameworks / 'QtDBus.framework'
if not dbus.exists() and any('QtDBus.framework/' in name for name in dependencies(frameworks / 'QtGui.framework/QtGui')):
    shutil.copytree(qt / 'lib' / dbus.name, dbus, symlinks=True, ignore=shutil.ignore_patterns('Headers', '_CodeSignature'))
    relocate(dbus / 'Versions/A/QtDBus')

for library in [*frameworks.glob('libjxl.*.dylib'), *frameworks.glob('libicuuc.*.dylib')]:
    for path in dependencies(library):
        name = Path(path).name
        dest = frameworks / name
        if dest.exists():
            continue
        if name.startswith('libjxl_cms.'):
            shutil.copyfile(brew / 'jpeg-xl/lib' / name, dest)
            relocate(dest)
        elif name.startswith('libicudata.'):
            icu = Path(os.environ.get('ICU_ROOT', brew / 'icu4c'))
            if (icu / 'lib' / name).samefile(icu / 'lib/libicudata.dylib'):
                dest.symlink_to('libicudata.dylib')

binaries = [executable, *frameworks.glob('*.framework/Versions/A/Qt*')]
binaries += [path for path in contents.rglob('*') if path.suffix in ('.so', '.dylib') and not path.is_symlink()]


def load_commands():
    output = subprocess.check_output(['otool', '-l', *binaries], text=True)
    for block in re.split(r'(?m)^(?=/.*:$)', output):
        if block:
            name, commands = block.split(':\n', 1)
            yield Path(name), commands


for binary, commands in load_commands():
    paths = re.findall(r'cmd LC_RPATH\s+cmdsize \d+\s+path (/.*?) \(offset', commands)
    if paths:
        args = [arg for path in paths for arg in ('-delete_rpath', path)]
        subprocess.run(['install_name_tool', *args, binary], check=True)

info = contents / 'Info.plist'
declared = plistlib.loads(info.read_bytes())['LSMinimumSystemVersion']
minimum = tuple(map(int, declared.split('.')))
for binary, commands in load_commands():
    for version in re.findall(r'\bminos ([\d.]+)', commands):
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
