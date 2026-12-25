"""Headless, read-only Win98 cold boot. See reports/A4.md."""
import os, http.server as h, sys, subprocess, tempfile, re, time
from pathlib import Path
if len(sys.argv) != 2 or sys.argv[1] not in ('ra2', 'yuri'):
    raise SystemExit('usage: python3 tools/coldboot.py ra2|yuri')
game = sys.argv[1]
Path('build').mkdir(exist_ok=True)
site = Path('../retro-gaming-site')
disks = {'c': site / 'windows98/windows98hdd.img', 'd': site / f'game/{game}.img'}
html = """<div id="s"><div></div><canvas></canvas></div><script src="/libv86.js"></script><script>
const log=m=>fetch('/log',{method:'POST',body:String(m)})
onerror=m=>log(m)
onunhandledrejection=e=>log(e.reason)
const vm=new V86({memory_size:256<<20,vram_size:16<<20,graphics_adapter:'bochs_vga',graphics_adapter_path:'v86-bochs-vga.js',wasm_path:'v86.wasm',bios:{url:'bios/seabios.bin'},vga_bios:{url:'bios/vgabios.bin'},screen_container:document.querySelector('#s'),hda:{url:'c',async:true,size:C_SIZE},hdb:{url:'d',async:true,size:D_SIZE},boot_order:0x213,autostart:true,acpi:false,audio:true,disable_keyboard:false})
vm.add_listener("emulator-ready",()=>log("ready"))
setInterval(async()=>{let q=await (await fetch('/key')).text()
if(q){for(let x of JSON.parse(q)) if(typeof x==="number")await new Promise(r=>setTimeout(r,x));else if(typeof x==="string")await vm.keyboard_send_text(x,70);else if(x.move)vm.bus.send("mouse-delta",x.move);else if(x.click)vm.bus.send("mouse-click",[x.click===1,false,false]);else await vm.keyboard_send_scancodes(x,55)}
document.querySelector('canvas').toBlob(b=>fetch('/shot',{method:'POST',body:b}))},2500)
</script>""".replace('C_SIZE', str(disks['c'].stat().st_size)).replace('D_SIZE', str(disks['d'].stat().st_size))

if os.environ.get("FRAME_TRACE"):
    trace = Path('build') / (game + '.jsonl')
    trace.touch(exist_ok=False)
    observer = Path('tools/observe.mjs').read_text().replace('export function observer', 'function observer')
    html += f"<script>const profile='{game}'\n" + observer + Path('tools/frame-trace.js').read_text() + "</script>"

if os.environ.get("COMPARE_FRAME"):
    frame = Path(os.environ["COMPARE_FRAME"]).read_bytes()
    if len(frame)!=800*600*2:
        raise ValueError('expected 800x600 RGB565')
    html += """<script>
    fetch('/reference').then(r=>r.arrayBuffer()).then(buffer=>{
      const ref=new Uint16Array(buffer)
      const canvas=document.querySelector('canvas')
      let best=ref.length+1,blank=false
      const poll=setInterval(()=>{
        if (canvas.width!==800 || canvas.height!==600) return
        const px=canvas.getContext('2d').getImageData(0,0,800,600).data
        let mismatch=0,nonzero=0
        for(let j=0,i=0;j<ref.length;j++,i+=4){
          const v=(px[i]>>3)<<11|(px[i+1]>>2)<<5|(px[i+2]>>3)
          if(v!==ref[j]) mismatch++
          if(v) nonzero++
        }
        if(!blank && !nonzero) { blank=true;log('zero frame at 800x600') }
        if(mismatch<best) {
          best=mismatch
          log('reference mismatch '+mismatch+'/'+ref.length)
          if(!mismatch)clearInterval(poll)
        }
      },100)
    })
    </script>"""

class Handler(h.BaseHTTPRequestHandler):

    def parse_request(self):
        if not super().parse_request():
            return False
        if self.headers.get('Host') != f'127.0.0.1:{self.server.server_port}' or self.headers.get('Sec-Fetch-Site', 'none') not in ('same-origin', 'none'):
            self.send_error(403)
            return False
        return True

    def log_message(self, *a):
        pass

    def reply(self, b, m='text/plain', cr=None):
        self.send_response(206 if cr else 200)
        if cr:
            self.send_header('Content-Range', cr)
        self.send_header('Content-Type', m)
        self.send_header('Content-Length', str(len(b)))
        self.send_header('Cache-Control', 'no-store')
        self.end_headers()
        self.wfile.write(b)

    def do_POST(self):
        b = self.rfile.read(int(self.headers.get('Content-Length', 0)))
        if self.path == '/trace' and os.environ.get('FRAME_TRACE'):
            with trace.open('ab') as out:
                out.write(b+b'\n')
        elif self.path == '/log':
            print(game, b[:200], flush=True)
        if self.path == '/shot':
            Path('build/' + game + '.png').write_bytes(b)
        self.reply(b'')

    def do_GET(self):
        p = self.path[1:].split('?')[0]
        if not p:
            return self.reply(html.encode(), 'text/html')
        if p == 'reference' and os.environ.get('COMPARE_FRAME'):
            return self.reply(frame, 'application/octet-stream')
        if p == 'key':
            k = Path('build/' + game + '.key')
            if not k.exists():
                return self.reply(b'')
            b = k.read_bytes()
            k.unlink()
            return self.reply(b)
        if p in disks:
            match = re.fullmatch('bytes=(\\d+)-(\\d+)', self.headers.get('Range', ''))
            if not match:
                return self.send_error(416)
            a, z = map(int, match.groups())
            if not (0 <= a <= z < disks[p].stat().st_size and z - a < 4194304):
                return self.send_error(416)
            with disks[p].open('rb') as f:
                f.seek(a)
                return self.reply(f.read(z - a + 1), 'application/octet-stream', f'bytes {a}-{z}/{disks[p].stat().st_size}')
        if p in ['libv86.js', 'v86-bochs-vga.js', 'v86.wasm', 'bios/seabios.bin', 'bios/vgabios.bin', 'v86-sb16.js', 'v86-ne2k.js']:
            return self.reply((site / p).read_bytes(), 'application/wasm' if p.endswith('wasm') else 'application/javascript')
        print(p, flush=True)
        self.send_error(404)
with h.ThreadingHTTPServer(('127.0.0.1', 0), Handler) as server, tempfile.TemporaryDirectory() as tmp:
    server.timeout = 1
    proc = subprocess.Popen(['/Applications/Google Chrome.app/Contents/MacOS/Google Chrome', '--headless=new', *(['--mute-audio'] if os.environ.get('COMPARE_FRAME') or os.environ.get('FRAME_TRACE') else []), '--no-first-run', '--user-data-dir=' + tmp, '--disable-background-networking', f'http://127.0.0.1:{server.server_port}'], stderr=subprocess.DEVNULL)
    try:
        end = time.time() + 1800
        while time.time() < end and (not Path('build/stop').exists()) and (proc.poll() is None):
            server.handle_request()
    finally:
        proc.terminate()
        proc.wait()
