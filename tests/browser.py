"""Local-only browser smoke test. Serve only the test and pinned GPU modules."""
import http.server as http
from pathlib import Path
import json, subprocess, tempfile, time, sys
ROOT = Path(__file__).resolve().parents[1]
bf = ROOT.parent/'Battlefield2_Recompile'
lock = dict(x.split() for x in (ROOT/'sources.lock').read_text().splitlines())
rev = lock[bf.name]
paths = {'/gpu.mjs':'web/gpu.mjs'}
for f in (bf/'web/gpu').glob('*.js'):
    paths['/gpu/'+f.name] = 'web/gpu/'+f.name
modules = {p:subprocess.check_output(['git','-C',bf,'show',rev+':'+f]) for p,f in paths.items()}
modules['/primary.mjs']=(ROOT/'web/primary.mjs').read_bytes()
modules['/files.mjs'] = (ROOT/'web/files.mjs').read_bytes()
modules['/worker.mjs'] = (ROOT/'tests/worker.mjs').read_bytes()
modules['/'] = b"""<script>
const done=x=>fetch('/result',{method:'POST',body:JSON.stringify(x)})
const w=new Worker('/worker.mjs',{type:'module'})
w.onmessage=e=>done(e.data)
w.onerror=e=>done({error:e.message})
</script>"""
if len(sys.argv)>1:
    frame=Path(sys.argv[1]).read_bytes()
    if len(frame) not in (800*600*2,1024*768*2) or not any(frame):
        raise ValueError('expected non-black guest RGB565 frame')
    modules['/guest.rgb565']=frame
    modules['/worker.mjs']=(ROOT/'tests/guest-frame.mjs').read_bytes()
class Handler(http.BaseHTTPRequestHandler):
    def log_message(self,*args): pass
    def do_GET(self):
        if self.path not in modules:
            return self.send_error(404)
        self.send_response(200)
        self.send_header('Content-Type','text/html' if self.path=='/' else 'text/javascript')
        self.end_headers()
        self.wfile.write(modules[self.path])
    def do_POST(self):
        if self.path!='/result':
            return self.send_error(404)
        self.server.result=json.loads(self.rfile.read(int(self.headers['Content-Length'])))
        self.send_response(204)
        self.end_headers()

with http.HTTPServer(('127.0.0.1',0), Handler) as server,tempfile.TemporaryDirectory() as tmp:
    if (ROOT/'tests/surface.cpp').is_file():
        core=ROOT.parent/'RecompCore'
        for name in ['guest_ddraw.hpp','ddraw_blit.hpp']:
            header=subprocess.check_output(['git','-C',core,'show',lock['RecompCore']+':runtime/'+name])
            (Path(tmp)/name).write_bytes(header)
        wasm=Path(tmp)/'surface.wasm'
        subprocess.run(['em++','-O2','-std=c++20','-I',tmp,str(ROOT/'tests/surface.cpp'),
                        '--no-entry','-sSTANDALONE_WASM','-sEXPORTED_FUNCTIONS=_fixture','-o',wasm],check=True)
        modules['/surface.wasm']=wasm.read_bytes()
    server.timeout=1
    server.result=None
    proc=subprocess.Popen(['/Applications/Google Chrome.app/Contents/MacOS/Google Chrome',
        '--headless=new','--no-first-run','--disable-background-networking','--user-data-dir='+tmp,
        f'http://127.0.0.1:{server.server_port}'],stderr=subprocess.DEVNULL)
    try:
        deadline=time.monotonic()+35
        while server.result is None and time.monotonic()<deadline and proc.poll() is None:
            server.handle_request()
        print(server.result)
        if not server.result or not server.result.get('ok'):
            raise SystemExit(1)
    finally:
        proc.terminate()
        proc.wait()
