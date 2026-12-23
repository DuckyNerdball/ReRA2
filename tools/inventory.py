"""Read-only FAT16 inventory for the two development images."""
import csv, hashlib, json, struct
from pathlib import Path
import pefile

ROOT = Path(__file__).resolve().parents[1]
IMAGES = ROOT.parent / "retro-gaming-site/game"
TARGETS = {"ra2": ("game.exe", "ra2.exe"), "yuri": ("gamemd.exe", "ra2md.exe")}
DIGESTS = {"ra2": "8d90e2eeb423b76b4a135b7e9f79723c3e0e809f779605f65c303c64025e2b55",
           "yuri": "c52643ab9c2816c801d1f4ed2164f65023b98a7cf846492ad5a934026cb7aa38"}


def files(f, meta):
    def read(offset, size):
        f.seek(offset)
        b = f.read(size)
        if len(b) != size:
            raise ValueError("truncated image")
        return b
    mbr = read(0, 512)
    lba, length = struct.unpack_from("<II", mbr, 454)
    base = lba * 512
    boot = read(base, 512)
    s, c, r, k, n, _, _, z = struct.unpack_from("<HBHBHHBH", boot, 11)
    if mbr[510:] != b'\x55\xaa' or mbr[450] != 6 or boot[54:62] != b'FAT16   ' or s != 512:
        raise ValueError("expected MBR FAT16")
    meta.update(lba=lba, sectors=length, cluster_bytes=c*s)
    fat = read(base+r*s, z*s)
    root = base+(r+k*z)*s
    data = root+((n*32+s-1)//s)*s
    seen = set()

    def chain(a):
        while a < 0xfff8:
            pos = data+(a-2)*c*s
            if a < 2 or a in seen or pos+c*s > base+length*512:
                raise ValueError("invalid FAT chain")
            seen.add(a)
            yield read(pos, c*s)
            a = struct.unpack_from("<H", fat, 2*a)[0]

    def walk(d, path="", short=""):
        parts = []
        for i in range(0, len(d), 32):
            e = d[i:i+32]
            if not e[0]:
                return
            if e[0] == 229:
                parts.clear()
                continue
            if e[11] == 15:
                parts.insert(0, e[1:11]+e[14:26]+e[28:32])
                continue
            alias = e[:8].decode("cp437").rstrip()
            if e[8] != 32:
                alias += "."+e[8:11].decode("cp437").rstrip()
            name = b"".join(parts).decode("utf-16le").split("\0")[0] or alias
            parts.clear()
            if e[0] == 46 or e[11]&8:
                continue
            a, length = struct.unpack_from("<HI", e, 26)
            if e[11]&16:
                if path or name.upper().startswith("C&C"):
                    yield from walk(b"".join(chain(a)), path+name+"/", short+alias+"/")
            else:
                yield path+name, short+alias, length, chain(a) if length else iter(())
    yield from walk(read(root, n*32))


def version(blob):
    with pefile.PE(data=blob) as pe:
        for v in getattr(pe, "VS_FIXEDFILEINFO", []):
            return ".".join(str(x) for w in (v.FileVersionMS, v.FileVersionLS)
                            for x in (w >> 16, w & 65535))


def inventory(game):
    meta, records = {}, {}
    with (IMAGES / (game+".img")).open("rb") as f:
        meta["sha256"] = hashlib.file_digest(f, "sha256").hexdigest()
        if meta["sha256"] != DIGESTS[game]:
            raise ValueError("unknown image "+game)
        for path, short, size, chunks in files(f, meta):
            if "/" not in path:
                continue
            key = path.split("/", 1)[1].lower()
            digest = hashlib.sha256()
            if key.endswith((".dll", ".exe")):
                blob = b"".join(chunks)[:size]
                try:
                    v = version(blob)
                except pefile.PEFormatError:
                    v = None
                meta.setdefault("pe_versions", {})[key] = v
                chunks = [blob]
            remaining = size
            for chunk in chunks:
                digest.update(chunk[:remaining])
                remaining -= min(remaining, len(chunk))
            if remaining or key in records:
                raise ValueError(path)
            records[key] = dict(path=path, short=short, bytes=size, sha256=digest.hexdigest())
    expected = {r["file"]: r["sha256"] for r in csv.DictReader(
        (ROOT/"docs/plan/assets.csv").read_text().splitlines()) if r["source"] in (game,"shared")}
    missing = sorted((set(expected) | set(TARGETS[game])) - records.keys())
    changed = sorted(k for k in expected.keys() & records.keys() if records[k]["sha256"] != expected[k])
    meta.update(files=len(records), missing=missing, changed=changed,
                programs={k: records[k]["sha256"] for k in TARGETS[game] if k in records},
                languages=[k for k in records if k.endswith((".csf","language.mix","langmd.mix"))])
    (ROOT/"private").mkdir(exist_ok=True)
    save("private/"+game+".json", dict(meta=meta, files=records))
    return meta


def save(path, obj):
    (ROOT/path).write_text(json.dumps(obj, ensure_ascii=False, indent=2, sort_keys=True)+"\n")


if __name__ == "__main__":
    result = {g:inventory(g) for g in TARGETS}
    save("reports/A1.json", result)
    if any(m["missing"] or m["changed"] for m in result.values()):
        raise SystemExit("check reports/A1.json")
