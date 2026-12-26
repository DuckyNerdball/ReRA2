"""In-memory ReRA2 LAN room directory for trusted local networks.

Run python3 tools/lan.py for browsers on this machine. For other machines bind
an explicit private address, e.g. python3 tools/lan.py --bind 192.168.1.20.
Each player runs their own launcher and selects http://192.168.1.20:8942 as
the directory. Add --allow-origin http://127.0.0.1:9000 for another launcher.
Plain HTTP, no account or transport security. Do not expose to the Internet.
No file server, game traffic, compatibility negotiation or match start.
"""
import argparse
from collections import deque
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from ipaddress import IPv4Address, IPv4Network
import json
import re
import secrets
from threading import Lock
from time import monotonic
from urllib.parse import urlsplit

GAMES = ('ra2', 'yuri', 'mental-omega')
CAPACITY = 8
LEASE = 90  # Allow background tabs with once-per-minute timers.
ORIGINS = {f'http://{host}:{port}' for host in ('127.0.0.1', 'localhost')
           for port in (8921, 8938, 8940, 8941)}
FIELDS = {
    'list': set(),
    'create': {'name', 'title'},
    'join': {'name', 'room'},
    'ready': {'room', 'revision', 'ready'},
    'transfer': {'room', 'revision', 'player'},
    'leave': set(),
}


def validate(msg):
    if not isinstance(msg, dict) or msg.get('game') not in GAMES:
        raise ValueError
    op = msg.get('op')
    if not isinstance(op, str) or op not in FIELDS or set(msg) != {'op', 'game', 'token'} | FIELDS[op]:
        raise ValueError
    for field in ('token', 'room', 'player'):
        if field in msg:
            size = 32 if field == 'token' else 16
            if not isinstance(msg[field], str) or not re.fullmatch('[a-f0-9]{%d}' % size, msg[field]):
                raise ValueError
    for field, limit in (('name', 20), ('title', 36)):
        if field in msg:
            value = msg[field]
            if not isinstance(value, str) or not value.isprintable() or not 1 <= len(value.strip()) <= limit:
                raise ValueError
            msg[field] = value.strip()
    if 'ready' in msg and type(msg['ready']) is not bool:
        raise ValueError
    if 'revision' in msg and type(msg['revision']) is not int:
        raise ValueError


class Room:
    def __init__(self, game, title):
        self.game = game
        self.title = title
        self.id = secrets.token_hex(8)
        self.members = {}  # Join order. Tokens are private and never serialized.
        self.host = None
        self.revision = 0

    def changed(self):
        if self.host not in self.members:
            self.host = next(iter(self.members), None)
        self.revision += 1
        for member in self.members.values():
            member['ready'] = False

    def remove(self, tokens):
        for token in tokens:
            del self.members[token]
        self.changed()

    def summary(self):
        return dict(id=self.id, title=self.title, host=self.members[self.host]['name'],
                    count=len(self.members), capacity=CAPACITY)

    def view(self, token):
        return dict(self.summary(), revision=self.revision, players=[
            dict(id=p['id'], name=p['name'], ready=p['ready'], host=k == self.host, me=k == token)
            for k, p in self.members.items()])


class Directory:
    def __init__(self):
        self.rooms = {}
        self.requests = {}
        self.lock = Lock()

    def expire(self, now):
        for room in list(self.rooms.values()):
            expired = [k for k, m in room.members.items() if m['expires'] <= now]
            if expired:
                room.remove(expired)
                if not room.members:
                    del self.rooms[room.id]
        for ip, times in list(self.requests.items()):
            if times[-1] <= now-10:
                del self.requests[ip]

    def dispatch(self, msg, ip):
        validate(msg)
        with self.lock:
            now = monotonic()
            self.expire(now)
            times = self.requests.setdefault(ip, deque())
            while times and times[0] <= now-10:
                times.popleft()
            if len(times) >= 120:
                return {'error': 'busy'}
            times.append(now)
            return self.apply(msg, now)

    def apply(self, msg, now):
        game, token, op = msg['game'], msg['token'], msg['op']
        room = next((r for r in self.rooms.values() if token in r.members), None)
        if room and room.game != game:
            return {'error': 'missing'}
        if op == 'leave':
            if room:
                room.remove([token])
                if not room.members:
                    del self.rooms[room.id]
                room = None
        elif op in ('create', 'join'):
            if room:
                return {'error': 'member'}
            if op == 'create':
                if len(self.rooms) >= 32:
                    return {'error': 'busy'}
                room = Room(game, msg['title'])
                self.rooms[room.id] = room
            else:
                room = self.rooms.get(msg['room'])
                if not room or room.game != game:
                    return {'error': 'missing'}
                if len(room.members) >= CAPACITY:
                    return {'error': 'full'}
                if any(p['name'].casefold() == msg['name'].casefold() for p in room.members.values()):
                    return {'error': 'name'}
            room.members[token] = dict(id=secrets.token_hex(8), name=msg['name'])
            room.changed()
        elif op in ('transfer', 'ready'):
            if not room or room.id != msg['room']:
                return {'error': 'missing'}
            if msg['revision'] != room.revision:
                return {'error': 'stale'}
            if op == 'ready':
                room.members[token]['ready'] = msg['ready']
            else:
                target = next((k for k, m in room.members.items() if m['id'] == msg['player']), None)
                if token != room.host or not target or target == token:
                    return {'error': 'stale'}
                room.host = target
                room.changed()
        if room:
            room.members[token]['expires'] = now+LEASE
            return {'room': room.view(token)}
        return {'rooms': [r.summary() for r in self.rooms.values() if r.game == game]}


class Handler(BaseHTTPRequestHandler):
    def setup(self):
        self.request.settimeout(5)
        super().setup()

    def log_message(self, *args):
        pass

    def respond(self, status, value=None):
        body = b'' if value is None else json.dumps(value).encode()
        self.send_response(status)
        self.send_header('Cache-Control', 'no-store')
        self.send_header('Content-Type', 'application/json')
        self.send_header('Content-Length', str(len(body)))
        if self.headers.get('Origin') in self.server.origins:
            self.send_header('Access-Control-Allow-Origin', self.headers['Origin'])
            self.send_header('Vary', 'Origin')
            self.send_header('Access-Control-Allow-Methods', 'POST')
            self.send_header('Access-Control-Allow-Headers', 'Content-Type')
            self.send_header('Access-Control-Allow-Private-Network', 'true')
            self.send_header('Access-Control-Max-Age', '600')
        self.end_headers()
        if body:
            self.wfile.write(body)

    def allowed(self):
        if self.path != '/lan/v1':
            self.respond(404)
        elif self.headers.get('Origin') not in self.server.origins:
            self.respond(403)
        else:
            return True

    def do_OPTIONS(self):
        if self.allowed():
            self.respond(204)

    def do_POST(self):
        if not self.allowed():
            return
        try:
            length = int(self.headers.get('Content-Length', '0'))
            if not 0 < length <= 1024 or self.headers.get_content_type() != 'application/json':
                return self.respond(400)
            msg = json.loads(self.rfile.read(length).decode())
            result = self.server.directory.dispatch(msg, self.client_address[0])
        except (ValueError, RecursionError):
            return self.respond(400, {'error': 'invalid'})
        self.respond(200, result)


class Server(ThreadingHTTPServer):
    def __init__(self, addr, origins):
        self.directory = Directory()
        self.origins = origins
        super().__init__(addr, Handler)

    def service_actions(self):
        with self.directory.lock:
            self.directory.expire(monotonic())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bind', type=IPv4Address, default='127.0.0.1')
    parser.add_argument('--port', type=int, default=8942)
    parser.add_argument('--allow-origin', action='append', default=[])
    args = parser.parse_args()
    if not any(args.bind in IPv4Network(net) for net in
               ('127.0.0.0/8', '10.0.0.0/8', '172.16.0.0/12', '192.168.0.0/16')):
        parser.error('Use a loopback or private IPv4 address.')
    for origin in args.allow_origin:
        url = urlsplit(origin)
        if url.scheme not in ('http', 'https') or not url.hostname or url.username or origin != f'{url.scheme}://{url.netloc}':
            parser.error('Expected a launcher origin, e.g. http://127.0.0.1:9000')
    with Server((str(args.bind), args.port), ORIGINS.union(args.allow_origin)) as server:
        print(f'LAN lobby at http://{args.bind}:{server.server_port}', flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass


if __name__ == '__main__':
    main()
