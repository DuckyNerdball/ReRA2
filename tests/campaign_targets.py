"""Synthetic branch-validation checks with no game input."""
import sys
from pathlib import Path
from types import SimpleNamespace
import capstone as cs

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from campaign_targets import dispatch, misses, tables

md = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_32)
md.detail = True
source = bytearray(256)
image = SimpleNamespace(base=0x1000, data=source, md=md)
source[:8] = bytes.fromhex('90 ff 50 04 c3 90 90 90')
source[0x84:0x88] = (0x1020).to_bytes(4,'little')
known = tables(['MOV dword ptr [ecx],0x1080 ', 'MOV dword ptr [ecx],0x2100 '],0x1080,0x1100)
assert known == {0x1080}
assert dispatch(image, cs, 0x1000, 0x1020, known)
assert not dispatch(image, cs, 0x1000, 0x1020, set())
assert not dispatch(image, cs, 0x1000, 0x1024, known)
source[:6] = bytes.fromhex('ff 15 84 10 00 00')
assert not dispatch(image, cs, 0x1000, 0x1020, known)

ole = {str(0x1084):'ole32.dll!OleSaveToStream'}
assert not dispatch(image, cs, 0x1000, 0x1020, known, ole)
source[0x8c:0x90] = (0x1020).to_bytes(4,'little')
assert dispatch(image, cs, 0x1000, 0x1020, known, ole)
assert not dispatch(image, cs, 0x1000, 0x1020, known, {str(0x1084):'unknown'})

row = dict(game='ra2', wasm='abc', error='missing-block', mission='test.map',
           caller='0x1000', target='0x1020')
assert list(misses([row], 'ra2','abc',{0x1000})) == [('test.map',0x1000,0x1020)]
for invalid in [dict(wasm='wrong'),dict(game='yuri'),dict(caller='0x2000'),dict(target='0x1000')]:
    try:
        list(misses([{**row, **invalid}], 'ra2','abc',{0x1000}))
    except ValueError:
        continue
    raise AssertionError(invalid)
print('Campaign dispatch validation passed')
