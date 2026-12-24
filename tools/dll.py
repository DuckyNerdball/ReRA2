"""Map the local COM server at a free guest address using PE base relocations."""
from boot import executable, load_image, pefile

NAME = 'blowfish.dll'
BASE = 0x3000000
SHA = '68e4896b1fc0e5828162fbefe1bfb2cc7a1dd4ac34957b5b0194550e36fe7992'


def server(tmp, tr, game='yuri'):
    blob = executable(dict(game=game,executable=NAME,sha256=SHA))
    path = tmp/NAME
    path.write_bytes(blob)
    with pefile.PE(str(path)) as pe:
        image = load_image(tr,path,BASE)
        assert image.base == BASE and image.size < 0x100000
        code = [(BASE+s.VirtualAddress,BASE+s.VirtualAddress+s.Misc_VirtualSize)
                for s in pe.sections if s.Characteristics & 0x20000000]
        exports = {e.name.decode():BASE+e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols}
        imports = {BASE+i.address-pe.OPTIONAL_HEADER.ImageBase:d.dll.decode().lower()+'!'+i.name.decode()
                   for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
        (tmp/'server.bin').write_bytes(bytes(image.data))
        meta = dict(name=NAME,base=BASE,entry=BASE+pe.OPTIONAL_HEADER.AddressOfEntryPoint,
                    imports=imports,exports=exports)
        # Include address-taken routines in the PE data sections (CRT and COM).
        callbacks = set()
        for page in pe.DIRECTORY_ENTRY_BASERELOC:
            for item in page.entries:
                if item.type == 3 and 0x2d000 <= item.rva < 0x36000:
                    target = int.from_bytes(image.data[item.rva:item.rva+4], 'little')
                    if any(a <= target < b for a,b in code):
                        callbacks.add(target)
        return image,code,meta,sorted(callbacks)
