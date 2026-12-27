"""Start the private download host. Only the lobby is reachable on the local subnet."""
from contextlib import ExitStack, closing
from errno import EADDRINUSE
from http.server import ThreadingHTTPServer
from http.client import HTTPConnection
from pathlib import Path

import discovery
import webbrowser
import sys
import os
from serve import Handler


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
        site.root = (Path(__file__).resolve().parent / 'site').resolve()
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
    main()
