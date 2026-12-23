"""Read PE metadata and check a pinned upstream dialog parser. No game execution."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile

import pefile

PARSER_SHA256 = "f7430ff54d60fbb2a1ff50abdb71a8911bc9a5b614c144538530c6240270db13"


def inspect(path, parser, work):
    data = path.read_bytes()
    pe = pefile.PE(data=data, fast_load=True)
    pe.parse_data_directories(directories=[
        pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_" + k] for k in ("RESOURCE", "IMPORT")
    ])
    languages = {e.id: len(e.directory.entries)
                 for t in pe.DIRECTORY_ENTRY_RESOURCE.entries if t.id == 5
                 for e in t.directory.entries}
    if not languages or None in languages or any(n != 1 for n in languages.values()):
        raise ValueError(f"{path.name}: expected numeric, single-language RT_DIALOG entries")
    out = work / "controls.json"
    subprocess.run([sys.executable, "-I", "-B", str(parser), "--exe", str(path.resolve()),
                    "--out", str(out)], check=True, stdout=subprocess.DEVNULL)
    dialogs = json.loads(out.read_text(encoding="utf8"))
    if set(dialogs) != {f"0x{i:X}" for i in languages}:
        raise ValueError("RT_DIALOG identifier mismatch")
    imports = {d.dll.decode().lower(): len(d.imports) for d in pe.DIRECTORY_ENTRY_IMPORT}
    return dict(file=path.name, sha256=hashlib.sha256(data).hexdigest(),
                dialogs=len(dialogs), controls=sum(len(d["controls"]) for d in dialogs.values()),
                imports=sum(imports.values()), by_dll=imports)


def main():
    args = argparse.ArgumentParser(description=__doc__)
    args.add_argument("parser", type=Path, help="path to upstream tools/dialogs.py")
    args.add_argument("programs", type=Path, nargs="+")
    a = args.parse_args()
    code = a.parser.read_bytes()
    if hashlib.sha256(code).hexdigest() != PARSER_SHA256:
        args.error("unexpected upstream parser digest")
    with tempfile.TemporaryDirectory() as tmp:
        work = Path(tmp)
        parser = work / "dialogs.py"
        parser.write_bytes(code)
        subprocess.run([sys.executable, "-I", "-B", str(parser), "--selftest"],
                       check=True, stdout=subprocess.DEVNULL)
        print(json.dumps([inspect(p, parser, work) for p in a.programs], indent=2))


if __name__ == "__main__":
    main()
