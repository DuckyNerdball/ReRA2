"""Test the directory and two independent browser clients. No game assets."""
from contextlib import closing
import http.client
import http.server
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import threading
import time

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT/'tools'))
import lan


def directory():
    store = lan.Directory()
    def call(n, op='list', game='ra2', **fields):
        return store.dispatch(dict(op=op, token=f'{n:032x}', game=game, **fields), '127.0.0.1')
    room = call(1, 'create', name='Alice', title='Test')['room']
    key = room['id']
    assert not call(2, game='yuri')['rooms']
    assert call(2, 'join', game='yuri', room=key, name='Bob')['error'] == 'missing'
    assert call(2, 'join', room=key, name='alice')['error'] == 'name'
    room = call(2, 'join', room=key, name='Bob')['room']
    assert 'token' not in json.dumps(room)
    rev = dict(revision=room['revision'], room=key)
    assert call(2, 'transfer', player=room['players'][0]['id'], **rev)['error'] == 'stale'
    assert call(1, 'ready', ready=True, **rev)['room']['players'][0]['ready']
    for i in range(3, 9):
        room = call(i, 'join', room=key, name=f'P{i}')['room']
    assert not any(p['ready'] for p in room['players'])
    assert call(9, 'join', room=key, name='P9')['error'] == 'full'
    assert call(1, 'ready', ready=True, **rev)['error'] == 'stale'
    store.rooms[key].members['%032x' % 1]['expires'] = 0
    assert call(2)['room']['host'] == 'Bob'
    store.expire(time.monotonic()+lan.LEASE+1)
    assert not call(2)['rooms']
    print('Directory: isolation, capacity, authorization, revisions, host expiry OK')


class Web(http.server.BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass

    def do_GET(self):
        path = self.path
        if path == '/lobby.mjs':
            data = (ROOT/'web/lobby.mjs').read_bytes()
        elif path == '/client':
            css = (ROOT/'web/index.html').read_bytes().split(b'</style>')[0]
            data = css + b'''</style><body><script type=module>
import {openLobby} from './lobby.mjs'
window.openLobby=openLobby
</script>'''
        elif path == '/':
            data = (ROOT/'tests/lobby.mjs').read_bytes()
            data = b'<body><script type=module>const endpoint="http://127.0.0.1:%d"\n' % self.server.port + data + b'</script>'
        else:
            return self.send_error(404)
        self.send_response(200)
        self.send_header('Content-Type','text/javascript' if path.endswith('.mjs') else 'text/html; charset=utf-8')
        self.end_headers()
        self.wfile.write(data)

    def do_POST(self):
        if self.path != '/result':
            return self.send_error(404)
        self.server.result=self.rfile.read(int(self.headers['Content-Length']))
        self.send_response(204)
        self.end_headers()


def browser():
    with http.server.ThreadingHTTPServer(('127.0.0.1',0), Web) as web:
        origin = f'http://127.0.0.1:{web.server_port}'
        with lan.Server(('127.0.0.1',0), {origin}) as server, tempfile.TemporaryDirectory() as tmp:
            web.port = server.server_port
            web.result = None
            for srv in (web, server):
                threading.Thread(target=srv.serve_forever, daemon=True).start()
            def request(source, path='/lan/v1', **extra):
                with closing(http.client.HTTPConnection('127.0.0.1', web.port, timeout=3)) as conn:
                    conn.request('POST', path, json.dumps(dict(op='list', game='ra2',token='a'*32,**extra)),
                                 {'Origin':source, 'Content-Type':'application/json'})
                    return conn.getresponse().status
            assert request('https://example.org') == 403
            assert request(origin, '/web/index.html') == 404
            assert request(origin, files=['no']) == 400
            assert request(origin) == 200
            chrome=os.getenv('CHROME','/Applications/Google Chrome.app/Contents/MacOS/Google Chrome')
            proc=subprocess.Popen([chrome,'--headless=new','--no-first-run','--disable-background-networking',
                                   '--user-data-dir='+tmp, origin],stderr=subprocess.DEVNULL)
            try:
                end=time.monotonic()+35
                while web.result is None and time.monotonic()<end and proc.poll() is None:
                    time.sleep(.1)
                if web.result!=b'OK':
                    raise AssertionError(web.result)
                assert not server.directory.rooms
                print('Chrome: EN + zh-CN, room sync, ready, transfer, leave, close OK')
            finally:
                proc.terminate()
                proc.wait()
                web.shutdown()
                server.shutdown()


if __name__ == '__main__':
    directory()
    if '--directory-only' not in sys.argv:
        browser()
