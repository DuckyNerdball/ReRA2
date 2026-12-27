"""Exercise the packaged launcher with actual mDNS and local HTTP on test ports."""
from contextlib import closing
from http.client import HTTPConnection
import json
import os
from pathlib import Path
import socket
import subprocess
import sys
import time

from zeroconf import IPVersion, Zeroconf


def post(host, token, op='list', path='/lan/v1', origin='http://127.0.0.1:8940', **fields):
    with closing(HTTPConnection(host, 18942, timeout=3)) as conn:
        conn.request('POST', path, json.dumps(dict(op=op, game='ra2', token=token*32, **fields)),
                     {'Origin': origin, 'Content-Type': 'application/json'})
        resp = conn.getresponse()
        return resp.status if resp.status != 200 else json.loads(resp.read())


def check():
    for i in range(100):
        if child.poll() is not None:
            raise RuntimeError('app exited')
        try:
            result = post('127.0.0.1', 'a')
            if not result.get('initializing'):
                break
        except OSError:
            pass
        time.sleep(.1)
    ip = result['address']
    assert ip and not result.get('leader')
    with closing(HTTPConnection('127.0.0.1', 18941, timeout=3)) as conn:
        conn.request('GET', '/')
        assert b'host.mjs' in conn.getresponse().read()
    with Zeroconf(interfaces=[ip], ip_version=IPVersion.V4Only) as zc:
        service = zc.get_service_info('_rera2._tcp.local.', 'ReRA2._rera2._tcp.local.', timeout=4000)
        assert service and service.port == 18942 and ip in service.parsed_addresses()
        assert socket.gethostbyname('rera2.local') == ip
    assert post(ip, 'b', path='/index.html') == 404
    assert post(ip, 'b', origin='https://untrusted.example') == 403
    build = 'c'*64
    key = post('127.0.0.1', 'a', 'create', name='Host', title='LAN', build=build)['room']['id']
    assert post('rera2.local', 'b')['rooms'][0]['id'] == key
    assert len(post(ip, 'b', 'join', room=key, name='Guest', build=build)['room']['players']) == 2
    assert len(post('127.0.0.1', 'a')['room']['players']) == 2
    post(ip, 'b', 'leave')
    assert not post('127.0.0.1', 'a', 'leave')['rooms']
    print('Packaged launcher, DNS-SD, mDNS, private IP, same directory, join and isolation OK')


if __name__ == '__main__':
    program = Path(sys.argv[1]).resolve()
    child = subprocess.Popen([program, '--no-browser'],
                             env=dict(os.environ, RERA2_SITE_PORT='18941', RERA2_LAN_PORT='18942'))
    try:
        check()
    finally:
        child.terminate()
        child.wait(timeout=8)
