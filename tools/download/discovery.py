"""Private IPv4 LAN lobby. Only the elected directory owns rera2.local."""
from contextlib import ExitStack
from ipaddress import IPv4Address, IPv4Network
from random import uniform
from socket import create_connection
from threading import Event, Thread

from lan import ORIGINS, Server

SERVICE = '_rera2._tcp.local.'
NAME = 'ReRA2.' + SERVICE
PORT = 8942
PRIVATE = tuple(map(IPv4Network, ('192.168.0.0/16', '10.0.0.0/8', '172.16.0.0/12')))


def interfaces():
    import ifaddr
    for adapter in ifaddr.get_adapters():
        if adapter.name.lower().startswith(('utun', 'tun', 'tap', 'docker', 'veth', 'vmnet', 'bridge')):
            continue
        for item in adapter.ips:
            if item.is_IPv4 and item.network_prefix < 32:
                ip = IPv4Address(item.ip)
                if any(ip in net for net in PRIVATE):
                    yield item.ip, IPv4Network((ip, item.network_prefix), strict=False)


def serve(stack, ip, port, network=None):
    server = stack.enter_context(Server((ip, port), ORIGINS))
    server.network = network
    thread = Thread(target=server.serve_forever, daemon=True)
    thread.start()
    stack.callback(thread.join)
    stack.callback(server.shutdown)
    return server


def elect(loopback, local, stop):
    from zeroconf import IPVersion, NonUniqueNameException, ServiceInfo, Zeroconf
    ip, port = local.server_address
    with Zeroconf(interfaces=[ip], ip_version=IPVersion.V4Only) as zc:
        info = ServiceInfo(SERVICE, NAME, port=port, server='rera2.local.',
                           parsed_addresses=[ip], properties={'version': '1'})
        # A single service instance keeps the guest's directory identical to the host's.
        while not stop.is_set():
            peer = zc.get_service_info(SERVICE, NAME, timeout=650)
            if peer and peer.port == port and peer.properties.get(b'version') == b'1':
                for addr in peer.parsed_addresses(IPVersion.V4Only):
                    if addr == ip or IPv4Address(addr) not in local.network:
                        continue
                    try:
                        with create_connection((addr, port), timeout=.6):
                            loopback.leader = addr
                            loopback.initializing = False
                        break
                    except OSError:
                        continue
                else:
                    loopback.leader = ip
                if stop.wait(3):
                    return
                continue
            if stop.wait(uniform(.05, .45)):
                return
            try:
                zc.register_service(info, ttl=10)
            except NonUniqueNameException:
                continue
            try:
                loopback.leader = ip
                loopback.initializing = False
                stop.wait()
            finally:
                zc.unregister_service(info)


def start(stack, port=PORT):
    loopback = serve(stack, '127.0.0.1', port)
    loopback.initializing = True
    stop = Event()

    try:
        for ip, network in interfaces():
            try:
                local = serve(stack, ip, port, network)
            except OSError:
                continue
            local.directory = loopback.directory
            loopback.private_ip = loopback.leader = ip
            break
        else:
            loopback.initializing = False
            return loopback
    except ImportError:
        loopback.initializing = False
        return loopback

    def worker():
        try:
            elect(loopback, local, stop)
        except (ImportError, OSError) as exc:
            print('LAN discovery unavailable:', exc, flush=True)
        finally:
            loopback.initializing = False

    # Firewalls may block multicast. Direct Connect still uses the private listener.
    thread = Thread(target=worker, daemon=True)
    thread.start()
    stack.callback(thread.join)
    stack.callback(stop.set)
    return loopback
