"""Translate the verified CRT entry through its first imported call."""
import subprocess
import sys
import tempfile
from pathlib import Path
from types import SimpleNamespace

import capstone as cs
from inventory import ROOT, IMAGES, files, hashlib, json, pefile

CORE = ROOT.parent / "RecompCore"
sys.path.insert(0, str(CORE))
from recompcore.dependencies import checked_kit
from recompcore.pe import load_image
from recompcore.translate import translate_block


def executable(profile):
    with (IMAGES / (profile["game"] + ".img")).open("rb") as f:
        for path, _, size, chunks in files(f, {}):
            if path.lower().endswith("/" + profile["executable"]):
                data = b"".join(chunks)[:size]
                if hashlib.sha256(data).hexdigest() != profile["sha256"]:
                    raise ValueError("profile mismatch")
                return data
    raise FileNotFoundError(profile["executable"])


def load(game, launcher=False):
    rev = (ROOT / "sources.lock").read_text().split()[1]
    if subprocess.check_output(["git", "-C", CORE, "rev-parse", "HEAD"], text=True).strip() != rev:
        raise ValueError("RecompCore revision mismatch")
    kit = checked_kit()
    sys.path.insert(0, str(kit / "tools/recomp"))
    import translate
    translate.configure_intrinsics({})
    profile = json.loads((ROOT / f"profiles/{game}.json").read_text())
    if launcher:
        exe = "ra2.exe" if game=="ra2" else "ra2md.exe"
        digest = json.loads((ROOT/"reports/A1.json").read_text())[game]["programs"][exe]
        profile = dict(game=game, executable=exe, sha256=digest, entry_va="0x40787f" if game=="ra2" else "0x4077df")
    blob = executable(profile)
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / profile["executable"]
        path.write_bytes(blob)
        image = load_image(translate, path)
        with pefile.PE(data=blob, fast_load=True) as pe:
            if image.base + pe.OPTIONAL_HEADER.AddressOfEntryPoint != int(profile["entry_va"],16):
                raise ValueError("entry mismatch")
    return kit, translate, profile, blob, image


def build(game, out):
    kit, translate, profile, blob, image = load(game)
    entry = int(profile["entry_va"], 16)
    with pefile.PE(data=blob) as pe:
        rva = pe.OPTIONAL_HEADER.AddressOfEntryPoint
        if image.base + rva != entry:
            raise ValueError("entry mismatch")
        imports = {i.address: d.dll.decode() + "!" + i.name.decode()
                   for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports if i.name}
    run = []
    image.md.detail = True
    for ins in image.md.disasm(image.data[rva:rva+256], entry):
        run.append((ins.address-image.base, ins.size))
        if ins.id == cs.x86.X86_INS_CALL:
            slot = ins.operands[0].mem.disp
            name = imports[slot]
            break
        if ins.group(cs.CS_GRP_JUMP) or ins.group(cs.CS_GRP_RET):
            raise ValueError("unexpected branch")
    else:
        raise ValueError("missing startup call")
    engine = translate.Translator(image, set(), SimpleNamespace(eager_flags=True, x87_direct=True))
    lines = translate_block(translate, engine, run)
    out.mkdir(parents=True, exist_ok=True)
    source = out / "boot.cpp"
    driver = (ROOT / "web/boot.cpp.in").read_text()
    source.write_text('#include "x86.h"\n#include "intrinsics.h"\n' + "\n".join(lines)
                      + "\n" + driver.replace("@ENTRY@", f"{entry:08x}").replace("@SLOT@", hex(slot)).replace("@NEXT@", hex(ins.address + ins.size)))
    wasm = out / "boot.wasm"
    subprocess.run(["em++", "-O2", "-std=c++20", "-I", kit/"runtime", source, "--no-entry",
                    "-sSTANDALONE_WASM", "-sEXPORTED_FUNCTIONS=_boot", "-o", wasm], check=True)
    print(game, hex(entry), hex(ins.address), hex(slot), name, flush=True)
    subprocess.run(["node", ROOT/"tests/boot.cjs", wasm, hex(slot)], check=True)


if __name__ == "__main__":
    build("yuri", ROOT/"build/yuri")
