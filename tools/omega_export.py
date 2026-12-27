"""Offline Ares 3.3.6 translation, confined to a private Wasm build directory."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import shutil
import struct
import sys
from tempfile import TemporaryDirectory

from boot import checked_kit, load_image, pefile, translate_block
from aot import guest_data
from startup import blocks
from omega_vectors import translate_crt

BASE = 0x3100000
DIGEST = '93ce890f387a6c1b3240a2dd7b674f25fec5a0e96f0b0d0306796b2edf7b5b83'


def read_profile(pe):
    base = pe.OPTIONAL_HEADER.ImageBase
    exports = {item.name.decode('ascii'): BASE + item.address for item in pe.DIRECTORY_ENTRY_EXPORT.symbols}
    section, = [s for s in pe.sections if s.Name == b'.syhks00']
    rows = section.get_data()[:section.Misc_VirtualSize]
    bindings = []
    for site, length, ptr, reserved in struct.iter_unpack('<IIII', rows):
        name = pe.get_string_at_rva(ptr-base).decode('ascii')
        if reserved or not 0x401000 <= site < 0x7e1604 or name not in exports:
            raise ValueError((site, length, name, reserved))
        bindings.append((site, length, name, exports[name]))
    imports = {BASE + i.address-base:d.dll.decode().lower()+'!'+i.name.decode()
               for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
    return dict(launcher=False, base=BASE, entry=BASE+pe.OPTIONAL_HEADER.AddressOfEntryPoint,
                sha256=DIGEST, imports=imports, bindings=bindings)


def export(root,out):
    path = root/'Ares.dll'
    if sha256(path.read_bytes()).hexdigest()!=DIGEST:
        raise ValueError('Expected the verified 3.3.6 Ares build')
    if out.exists():
        raise FileExistsError(out)
    sys.path.insert(0,str(checked_kit()/'tools/recomp'))
    import translate
    translate.configure_intrinsics({})
    image = load_image(translate,path,BASE)
    with pefile.PE(str(path)) as pe:
        profile=read_profile(pe)
        code=[(BASE+s.VirtualAddress,BASE+s.VirtualAddress+s.Misc_VirtualSize)
              for s in pe.sections if s.Characteristics & 0x20000000]
        targets = {row[3] for row in profile['bindings']}
        for page in pe.DIRECTORY_ENTRY_BASERELOC:
            for item in page.entries:
                if item.type!=3:continue
                if any(lo<=BASE+item.rva<hi for lo,hi in code) and image.data[item.rva-1]!=0xb8:continue
                value,=struct.unpack_from('<I',image.data,item.rva)
                if any(lo<=value<hi for lo,hi in code):targets.add(value)
    print(len(profile['bindings']),len(targets),'entries',flush=True)
    # The error path calls the exception helper and is immediately followed
    # by the five-entry switch table indexed at 03124e46. Never decode its
    # first byte as OUTSD. Keep the call and its real stack return address.
    table=BASE+0x24e98
    if struct.unpack_from('<5I',image.data,table-BASE) != (
            0x3124e6f,0x3124e4d,0x3124e68,0x3124e54,0x3124e8e):
        raise ValueError('unexpected Ares switch table')
    def checked(kit,engine,run):
        pc=BASE+run[0][0]
        try:
            lines=list(translate_block(kit,engine,run))
        except translate.TranslateError:
            if not 0x3176e81 <= pc <= 0x3191d63:
                raise
            lines=[]
        if not lines or any('recomp_unmodelled(' in line for line in lines):
            if not 0x3176e81 <= pc <= 0x3191d63:
                raise ValueError(f'unsupported extension code at {pc:#x}')
            lines=translate_crt(kit,engine,run)
        if any('recomp_unmodelled(' in line or 'recomp_out(' in line or 'outsd(c)' in line for line in lines):
            raise ValueError(f'incomplete translation at {pc:#x}')
        return lines
    units=blocks(translate,image,profile['entry'],code,100000,callbacks=sorted(targets),
                 emit=checked,no_return={table-5})
    profile['unsupported']={}
    if len(units)>=100000 or targets-units.keys():raise ValueError('Incomplete translation')
    out.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=out.parent) as tmp:
        package=Path(tmp)/'ares'
        package.mkdir()
        shutil.copyfile(root/'Resources/license_ares.txt',package/'license_ares.txt')
        (package/'meta.json').write_text(json.dumps(profile))
        src=package/'src'
        src.mkdir()
        header='#include "x86.h"\n#include "intrinsics.h"\n#define TAIL_FN(addr) recomp_jump(c,0x##addr)\n'
        header+='#include <setjmp.h>\njmp_buf *recomp_seh_frame_enter(X86*);\nvoid recomp_seh_land(X86*);\nvoid recomp_seh_frame_leave(X86*);\n'
        parts={}
        pcs=sorted(units)
        for i in range(0,len(pcs),4096):
            chunk=pcs[i:i+4096]
            name=f'blocks_{chunk[0]:08x}.cpp'
            (src/name).write_text(header+'\n'.join(units[pc] for pc in chunk))
            parts[name]=chunk
        (src/'manifest.json').write_text(json.dumps(parts))
        raw=Path(tmp)/'mapped.bin'
        raw.write_bytes(image.data)
        (package/'data.bin').write_bytes(guest_data(raw,src,BASE))
        package.rename(out)
    print(len(units),'translated blocks')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root',type=Path)
    parser.add_argument('output',type=Path)
    args=parser.parse_args()
    export(args.root,args.output)
