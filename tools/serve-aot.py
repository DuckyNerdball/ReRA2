"""Serve a private, local AOT package and read only the mounted asset extents."""
import argparse
from hashlib import sha256
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
import os
from pathlib import Path
import re

WEB = Path(__file__).resolve().parents[1] / 'web'
BLOCK = 1 << 20


def read_ranges(fd, ranges, start, length):
    data = bytearray()
    for a, b in ranges:
        if start < b - a:
            n = min(length - len(data), b - a - start)
            chunk = os.pread(fd, n, a + start)
            if len(chunk) != n:
                raise IOError('truncated asset')
            data.extend(chunk)
        if len(data) == length:
            return bytes(data)
        start = max(0, start - (b - a))
    raise IOError('invalid asset range')


def index_assets(fd, mount):
    objects, mounts, paths = {}, [], {}
    for name, ranges in mount['entries'].items():
        if Path(name).suffix.lower() not in {
                '.mix', '.ini', '.csf', '.mmx', '.mmp', '.yrm', '.yro',
                '.lcf', '.dat', '.fnt', '.tlb', '.wav', '.bmp'}:
            continue
        if name.lower() in {'movies01.mix', 'movies02.mix', 'movmd03.mix'}:
            continue
        size = sum(b - a for a, b in ranges)
        blocks, h = [], sha256()
        for offset in range(0, size, BLOCK):
            chunk = read_ranges(fd, ranges, offset, min(BLOCK, size - offset))
            h.update(chunk)
            blocks.append(sha256(chunk).hexdigest())
        digest = h.hexdigest()
        objects[digest] = dict(size=size, blocks=blocks)
        mounts.append(dict(size=size, path=name, digest=digest))
        paths[f'/objects/sha256/{digest[:2]}/{digest}'] = ranges, size
    return dict(objects=objects, mounts=mounts, blockSize=BLOCK), paths


def serve(out, mount, fd, port):
    start = int.from_bytes(os.pread(fd, 4, 454), 'little') * 512
    boot = os.pread(fd, 512, start)
    volume = dict(serial=int.from_bytes(boot[39:43], 'little'),
                  label=boot[43:54].decode('ascii').rstrip(), sectors=boot[13])
    game = mount['game']
    if game not in {'ra2', 'yuri'} or json.loads((out/'meta.json').read_bytes())['game'] != game:
        raise ValueError('incorrect package')
    menu, paths = index_assets(fd, mount)
    config = dict(menu=menu, profile=game, release='dev', volume=volume,
                  wasm='./debug.wasm')
    manifests = {'/versions.json': {game: dict(release='dev', config='./config.json')},
                 '/config.json': config}
    static = {'/': WEB/'index.html', '/server.bin': out/'server.bin'}
    static.update({'/'+p.name: p for p in [*WEB.glob('*.mjs'), *WEB.glob('cover-*.png')]})
    for prefix in ('', 'launcher/'):
        for name in ('debug.wasm', 'pe.bin', 'meta.json'):
            static['/'+prefix+name] = out/prefix/name
    for file in static.values():
        if not file.is_file():
            raise FileNotFoundError(file)

    class Handler(BaseHTTPRequestHandler):
        def do_GET(self):
            path = self.path
            if self.headers.get('Host') != f'127.0.0.1:{self.server.server_port}':
                return self.send_error(403)
            if self.headers.get('Sec-Fetch-Site') not in (None, 'same-origin', 'none'):
                return self.send_error(403)
            content_type = 'application/octet-stream'
            partial = None
            if path in manifests:
                data = json.dumps(manifests[path]).encode()
                content_type = 'application/json'
            elif path in paths:
                match = re.fullmatch(r'bytes=(\d+)-(\d+)', self.headers.get('Range', ''))
                if not match:
                    return self.send_error(416)
                a, b = map(int, match.groups())
                ranges, size = paths[path]
                if not 0 <= a <= b < size:
                    return self.send_error(416)
                partial = f'bytes {a}-{b}/{size}'
                data = read_ranges(fd, ranges, a, b - a + 1)
            elif path in static:
                file = static[path]
                content_type = {'.png':'image/png', '.mjs': 'text/javascript', '.html': 'text/html',
                                '.wasm': 'application/wasm'}.get(file.suffix, content_type)
                data = file.read_bytes()
            else:
                return self.send_error(404)
            self.send_response(206 if partial else 200)
            self.send_header('Content-Type', content_type)
            self.send_header('Content-Length', str(len(data)))
            self.send_header('Cache-Control', 'no-store')
            self.send_header('Cross-Origin-Resource-Policy', 'same-origin')
            if partial:
                self.send_header('Content-Range', partial)
            self.end_headers()
            self.wfile.write(data)

    with ThreadingHTTPServer(('127.0.0.1', port), Handler) as server:
        print(f'http://127.0.0.1:{server.server_port}/', flush=True)
        server.serve_forever()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('package', type=Path)
    parser.add_argument('--mount', type=Path, help='instead of the packaged mount.json')
    parser.add_argument('--port', type=int, default=8921)
    args = parser.parse_args()
    path = args.mount or args.package/'mount.json'
    mount = json.loads(path.read_bytes())
    with (path.parent/mount['image']).open('rb') as disk:
        serve(args.package, mount, disk.fileno(), args.port)
