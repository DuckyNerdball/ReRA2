"""Bundle the private download directory with Python and mDNS on the target OS."""
import argparse
from pathlib import Path
import os
import plistlib
import subprocess
import sys
from tempfile import TemporaryDirectory


def package(source, output):
    import zeroconf, ifaddr  # Fail before packaging if the discovery runtime is missing.
    if output.exists():
        raise FileExistsError(output)
    if not (source/'site/host.mjs').is_file() or (source/'site/objects').exists():
        raise ValueError('Expected a download build')
    output.parent.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=output.parent) as tmp:
        work = Path(tmp).resolve()
        subprocess.run([sys.executable, '-m', 'PyInstaller', '--noconfirm', '--clean',
                        '--name', 'ReRA2', '--onedir', '--windowed', '--collect-all', 'zeroconf',
                        '--distpath', str(work/'dist'), '--workpath', str(work/'work'),
                        '--specpath', str(work), '--add-data', str(source.resolve()/'site')+os.pathsep+'site',
                        str(source.resolve()/'start.py')], check=True)
        bundle = work/'dist/ReRA2'
        if sys.platform == 'darwin':
            bundle = bundle.with_suffix('.app')
            plist = bundle/'Contents/Info.plist'
            info = plistlib.loads(plist.read_bytes())
            info.update(NSLocalNetworkUsageDescription='Find ReRA2 rooms and connect to players on your local network.',
                        NSBonjourServices=['_rera2._tcp'], CFBundleIdentifier='game.rera2.launcher')
            plist.write_bytes(plistlib.dumps(info))
            subprocess.run(['codesign', '--force', '--deep', '--sign', '-', str(bundle)], check=True)
        bundle.rename(output)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('source', type=Path)
    cli.add_argument('output', type=Path)
    args = cli.parse_args()
    package(args.source, args.output)
