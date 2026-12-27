"""Start the local download host. Only the lobby is reachable on the local subnet."""
from contextlib import ExitStack, closing
from errno import EADDRINUSE
from http.server import ThreadingHTTPServer
from http.client import HTTPConnection
from pathlib import Path

import hashlib
import json

import discovery
import webbrowser
import sys
import os
from serve import Handler


def engine_routes(root):
    # The portable ZIP stores each engine once, under its stable public name.
    # Preserve the same versioned URLs as the web client.
    routes = root / 'engine-routes.json'
    if not routes.is_file():
        return {}
    aliases = json.loads(routes.read_bytes())
    directory = root.parent / 'engines'
    sums = json.loads((directory/'checksums.json').read_bytes())
    modules = {'ra2.wasm','yuri.wasm','ra2-launcher.wasm','yuri-launcher.wasm','omega.wasm'}
    if set(sums) != modules | {'manifest.json'} or len(aliases) != len(modules) or set(aliases.values()) != modules:
        raise ValueError('Incomplete ReRA2 package. Extract the full ZIP.')
    for name, expected in sums.items():
        with (directory/name).open('rb') as f:
            if hashlib.file_digest(f, 'sha256').hexdigest() != expected:
                raise ValueError('Damaged file '+name+'. Extract the full ZIP.')
    return {url: name for url, name in aliases.items()}


def main():
    port = int(os.getenv('RERA2_SITE_PORT', 8941))
    url = f'http://127.0.0.1:{port}/'
    with ExitStack() as stack:
        try:
            site = stack.enter_context(ThreadingHTTPServer(('127.0.0.1', port), Handler))
        except OSError as exc:
            if exc.errno != EADDRINUSE or '--no-browser' in sys.argv:
                raise
            # Another copy of this launcher may already own the user's installation.
            with closing(HTTPConnection('127.0.0.1', port, timeout=2)) as conn:
                conn.request('GET', '/')
                if b'src="./host.mjs"' not in conn.getresponse().read(128 * 1024):
                    raise
            webbrowser.open(url)
            return
        directory = Path(__file__).resolve().parent
        site.root = directory / ('web' if (directory/'web').is_dir() else 'site')
        site.aliases = engine_routes(site.root)
        try:
            discovery.start(stack, int(os.getenv('RERA2_LAN_PORT', 8942)))
        except OSError as error:
            if error.errno != EADDRINUSE:
                raise
            print('Port 8942 already in use. Check the directory address in LAN.')

        print('Open', url, 'in Chrome or Edge. Press Ctrl+C to stop.', flush=True)
        try:
            if '--no-browser' not in sys.argv:
                webbrowser.open(url)
            site.serve_forever()
        except KeyboardInterrupt:
            pass


if __name__ == '__main__':
    if sys.version_info < (3, 11):
        sys.exit('Please install Python 3.11 or later.')
    main()
