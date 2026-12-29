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
    call(2, 'ready', ready=True, **rev)
    assert call(1, 'start', **rev)['error'] == 'stale'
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


def duel(game):
    store = lan.Directory()
    build = 'a' * 64

    def call(n, op='list', **fields):
        return store.dispatch(dict(op=op, token=f'{n:032x}', game=game, **fields), '127.0.0.1')

    def invalid(op, **fields):
        try:
            call(1, op, **fields)
        except ValueError:
            return
        raise AssertionError(op)

    for value in (None, 'a'*63, 'A'*64, build+'a'):
        invalid('create', name='A', title='Test', build=value)

    key = call(1, 'create', name='A', title='Test', build=build)['room']['id']
    summary, = call(2)['rooms']
    assert summary['capacity'] == 2 and summary['build'] == build
    assert call(2, 'join', name='B', room=key)['error'] == 'build'
    assert call(2, 'join', name='B', room=key, build='b'*64)['error'] == 'build'
    room = call(2, 'join', name='B', room=key, build=build)['room']
    assert call(3, 'join', name='C', room=key, build=build)['error'] == 'full'
    rev = dict(room=key, revision=room['revision'])
    options = dict(speed=0, credits=7500, units=0, shortGame=False, redeploy=False, crates=True, superWeapons=True)
    invalid('options', options=dict(options, crates=1), **rev)
    invalid('options', options=dict(options, speed=True), **rev)
    invalid('options', options=dict(options, credits=5100), **rev)
    assert call(2, 'options', options=options, **rev)['error'] == 'stale'
    call(2, 'ready', ready=True, **rev)
    changed = call(1, 'options', options=options, **rev)['room']
    assert not any(p['ready'] for p in changed['players'])
    assert call(2)['room']['options'] == options
    assert call(1, 'ready', ready=True, **rev)['error'] == 'stale'
    rev['revision'] = changed['revision']
    call(1, 'ready', ready=True, **rev)
    assert call(1, 'start', **rev)['error'] == 'stale'
    call(2, 'ready', ready=True, **rev)
    assert call(2, 'map', map='f'*64, **rev)['error'] == 'stale'
    mapped = call(1, 'map', map='d'*64, **rev)['room']
    assert mapped['map'] == 'd'*64 and not any(p['ready'] for p in mapped['players'])
    assert call(2)['room']['map'] == mapped['map']
    assert call(1, 'start', **rev)['error'] == 'stale'
    rev['revision'] = mapped['revision']
    for i in (1, 2):
        call(i, 'ready', ready=True, **rev)
    assert call(2, 'start', **rev)['error'] == 'stale'
    assert call(1, 'start', room=key, revision=0)['error'] == 'stale'
    session = call(1, 'start', **rev)['room']['session']
    assert call(2)['room']['session'] == session
    assert not call(3)['rooms']
    assert call(3, 'join', name='C', room=key, build=build)['error'] == 'missing'
    assert call(1, 'start', **rev)['error'] == 'stale'
    assert call(2, 'ready', ready=False, **rev)['error'] == 'stale'
    assert call(1, 'transfer', player=room['players'][1]['id'], **rev)['error'] == 'stale'

    for sdp in ('', None, 'x'*16385):
        invalid('signal', session=session, sdp=sdp, **rev)
    wrong = ('1' if session[0] == '0' else '0') + session[1:]
    assert call(1, 'signal', session=wrong, sdp='offer', **rev)['error'] == 'stale'
    signal = dict(session=session, **rev)
    assert call(3, 'signal', sdp='offer', **signal)['error'] == 'missing'
    assert call(2, 'signal', sdp='answer', **signal)['error'] == 'stale'
    assert 'sdp' not in call(1, 'signal', sdp='offer', **signal)['room']
    assert call(1, 'signal', sdp='duplicate', **signal)['error'] == 'stale'
    assert call(2)['room']['sdp'] == 'offer'
    assert call(2, 'signal', sdp='answer', **signal)['room']['sdp'] == 'offer'
    assert call(2, 'signal', sdp='duplicate', **signal)['error'] == 'stale'
    assert call(1)['room']['sdp'] == 'answer'
    assert not call(3)['rooms']
    if game == 'ra2':
        call(2, 'leave')
    else:
        store.expire(time.monotonic()+40)
    assert not store.rooms and not call(1)['rooms']
    print(game, 'duel: build, start, private signaling, cleanup OK')


def multiplayer(count):
    store = lan.Directory()
    build = 'c' * 64

    def call(i, op='list', **fields):
        return store.dispatch(dict(op=op, game='ra2', token=f'{i:032x}', **fields), '127.0.0.1')

    room = call(0, 'create', name='P0', title='Test', capacity=8, build=build)['room']
    for i in range(1, count):
        room = call(i, 'join', name=f'P{i}', room=room['id'], build=build)['room']
    rev = dict(room=room['id'], revision=room['revision'])
    ids = [p['id'] for p in room['players']]
    for i in range(count):
        assert call(0, 'start', **rev)['error'] == 'stale'
        call(i, 'ready', ready=True, **rev)
    session = call(0, 'start', **rev)['room']['session']
    for i in range(1, count):
        call(0, 'signal', session=session, player=ids[i], sdp=f'offer{i}', **rev)
    for i in range(1, count):
        assert call(i)['room']['sdps'] == {ids[0]: f'offer{i}'}
        assert call(i, 'signal', session=session, player=ids[-1], sdp='wrong', **rev)['error'] == 'stale'
        call(i, 'signal', session=session, player=ids[0], sdp=f'answer{i}', **rev)
    assert call(0)['room']['sdps'] == {ids[i]: f'answer{i}' for i in range(1, count)}
    print(count, 'seats: readiness and private signaling OK')


class Web(http.server.BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass

    def do_GET(self):
        path = self.path
        if path in ('/lobby.mjs', '/battle-maps.mjs', '/paired-host.mjs'):
            data = (ROOT/'web'/path[1:]).read_bytes()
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
    for count in range(1, 9):
        multiplayer(count)
    for game in lan.GAMES:
        duel(game)
    if '--directory-only' not in sys.argv:
        browser()
