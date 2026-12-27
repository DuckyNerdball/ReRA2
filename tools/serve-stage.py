"""Loopback-only 206 and range trace harness for the private staging tree."""
import argparse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
from pathlib import Path
import re
from time import monotonic

TYPES = {'.png':'image/png','.json':'application/json','.html':'text/html','.mjs':'text/javascript',
         '.wasm':'application/wasm','.bin':'application/octet-stream'}


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass

    def do_GET(self):
        if self.headers.get('Host') != f'127.0.0.1:{self.server.server_port}':
            return self.send_error(403)
        if self.headers.get('Sec-Fetch-Site','none') not in ('none','same-origin'):
            return self.send_error(403)
        key = self.path[1:] or 'index.html'
        if not re.fullmatch('[a-zA-Z0-9_./-]+', key):
            return self.send_error(404)
        root = self.server.root
        if key in getattr(self.server, 'aliases', {}):
            root = root.parent / 'engines'
            key = self.server.aliases[key]
        p = (root / key).resolve()
        if not p.is_relative_to(root) or not p.is_file():
            return self.send_error(404)
        size = p.stat().st_size
        partial = key.startswith('objects/sha256/')
        start, end = 0, size-1
        if partial:
            match = re.fullmatch(r'bytes=(\d+)-(\d+)', self.headers.get('Range',''))
            if not match:
                return self.send_error(416)
            start,end = map(int,match.groups())
            if not 0 <= start <= end < size:
                return self.send_error(416)
        elif p.suffix not in TYPES:
            return self.send_error(404)
        self.send_response(206 if partial else 200)
        self.send_header('Content-Type',TYPES.get(p.suffix,'application/octet-stream'))
        self.send_header('Cache-Control','no-store')
        self.send_header('Content-Length',str(end-start+1))
        if partial:
            self.send_header('Content-Range',f'bytes {start}-{end}/{size}')
        self.end_headers()
        with p.open('rb') as source:
            source.seek(start)
            left = end-start+1
            while left:
                chunk = source.read(min(left,256*1024))
                if not chunk:
                    raise EOFError(key)
                self.wfile.write(chunk)
                left -= len(chunk)
        print(json.dumps(dict(key=key,start=start,size=end-start+1,at=monotonic())),flush=True)


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('tree',type=Path)
    p.add_argument('--port',type=int,default=8938)
    args = p.parse_args()
    if not (args.tree/'versions.json').is_file() or not (args.tree/'releases').is_dir():
        p.error('expected a staged tree')
    with ThreadingHTTPServer(('127.0.0.1',args.port), Handler) as server:
        server.root = args.tree.resolve()
        server.serve_forever()
