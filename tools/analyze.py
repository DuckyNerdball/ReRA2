"""Static inventory only. Linear sweep is not a reachable control flow graph."""
from collections import Counter
import capstone as cs
from inventory import *


def analyze(game, blob):
    name = TARGETS[game][0]
    digest = hashlib.sha256(blob).hexdigest()
    if digest != json.loads((ROOT/"reports/A1.json").read_text())[game]["programs"][name]:
        raise ValueError("A1 mismatch")
    with pefile.PE(data=blob) as pe:
        h = pe.OPTIONAL_HEADER
        if pe.FILE_HEADER.Machine != 0x14c or h.Magic != 0x10b:
            raise ValueError("not PE32 x86")
        imports = {d.dll.decode().lower(): sorted(
            i.name.decode() if i.name else f"#{i.ordinal}" for i in d.imports)
            for d in pe.DIRECTORY_ENTRY_IMPORT}
        resources = {str(t.id or t.name):len(t.directory.entries)
                     for t in pe.DIRECTORY_ENTRY_RESOURCE.entries}
        decoder = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_32)
        decoder.skipdata = True
        counts, indirect, sections = Counter(), [], []
        for s in pe.sections:
            if not s.Characteristics & 0x20000000:
                continue
            sections.append(s.Name.rstrip(b'\0').decode())
            for addr, size, op, arg in decoder.disasm_lite(s.get_data()[:s.Misc_VirtualSize], s.VirtualAddress):
                counts[op] += 1
                if op in ("call","jmp") and not arg.startswith(("0x","-0x")) and arg != "0":
                    indirect.append([hex(addr), op, arg])
        profile = dict(game=game, executable=name, sha256=digest, pe_version=version(blob),
                       base=hex(h.ImageBase), entry_rva=hex(h.AddressOfEntryPoint),
                       entry_va=hex(h.ImageBase+h.AddressOfEntryPoint), release="unverified",
                       gaps=["Verify patch provenance and language beyond menu version",
                             "Resolve reachable indirect targets and translation coverage",
                             "Trace COM methods, dynamic imports, audio/video and input"])
        reference = json.loads((ROOT/"reports/A4-versions.json").read_text()).get(game,{})
        if reference.get("sha256")==digest:
            profile["menu_version"]=reference["menu_version"]
        save(f"profiles/{game}.json", profile)
        save(f"private/{game}-indirect.json", indirect)
        return dict(sections=sections, imports=imports, resource_counts=resources,
                    linear_sweep=dict(mnemonics=counts, indirect_candidates=len(indirect)))


def run(game):
    with (IMAGES/(game+".img")).open("rb") as f:
        for path, _, size, chunks in files(f, {}):
            if path.lower().endswith("/"+TARGETS[game][0]):
                return analyze(game, b"".join(chunks)[:size])
    raise FileNotFoundError(game)


if __name__ == "__main__":
    for game in TARGETS:
        report = run(game)
        save(f"reports/A3-{game}.json", report)
        print(game, sum(map(len,report["imports"].values())), report["resource_counts"].get("5"),
              report["linear_sweep"]["indirect_candidates"])
