"""Build using an installed T32 SDK and Guppy."""
import os
from pathlib import Path
import shutil
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
build = root / 'build'
lib = Path(os.environ.get('T32_LIBDIR', str(Path.home() / '.local/lib/t32')))
build.mkdir(exist_ok=True)

def run(*args):
    subprocess.run([str(a) for a in args], cwd=root, check=True)

for name in ('crt0-blackjack.o', 'libt32.a'):
    if not (lib / name).is_file():
        raise SystemExit('Missing SDK file: ' + str(lib / name))
for tool in ('t32-cc', 't32-as', 't32-ld'):
    if not shutil.which(tool):
        raise SystemExit('Missing SDK tool on PATH: ' + tool)
run('t32-cc', '-S', root / 'src/uname.c', '-o', build / 'uname.s')
run('t32-as', '-f', 'obj', build / 'uname.s', '-o', build / 'uname.o')
run('t32-ld', '-Ttext', '0x00068000', lib / 'crt0-blackjack.o',
    build / 'uname.o', lib / 'libt32.a', '-o', build / 'uname.bin')
if sys.argv[1] == 'deb':
    stage = build / 'stage'
    if stage.exists():
        shutil.rmtree(stage)
    shutil.copytree(root / 'packaging/t32', stage)
    target = stage / 'usr/bin/uname'
    target.parent.mkdir(parents=True)
    shutil.copyfile(build / 'uname.bin', target)
    target.chmod(0o755)
    deb = build / 'coreutils-t32.deb'
    run('guppy', 'dpkg-deb', '--build', stage, deb)
    run('guppy', 'pkg', 'info', 'local:' + str(deb))
    print('PASS', deb)
