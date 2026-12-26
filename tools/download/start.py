"""Start the private download host. No public listener or resource downloads."""
from contextlib import ExitStack
from errno import EADDRINUSE
from http.server import ThreadingHTTPServer
from pathlib import Path
from threading import Thread

from lan import ORIGINS, Server
from serve import Handler


def main():
    with ExitStack() as stack:
        site = stack.enter_context(ThreadingHTTPServer(('127.0.0.1', 8941), Handler))
        site.root = Path(__file__).resolve().parent / 'site'
        try:
            directory = stack.enter_context(Server(('127.0.0.1', 8942), ORIGINS))
        except OSError as error:
            if error.errno != EADDRINUSE:
                raise
            print('Port 8942 already in use. Check the directory address in LAN.')
        else:
            Thread(target=directory.serve_forever, daemon=True).start()
            stack.callback(directory.shutdown)
        print('Open http://127.0.0.1:8941/ in Chrome or Edge. Press Ctrl+C to stop.', flush=True)
        try:
            site.serve_forever()
        except KeyboardInterrupt:
            pass


if __name__ == '__main__':
    main()
