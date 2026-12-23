"""Inventory external map candidates. Package contents are tracked separately."""
from inventory import ROOT, TARGETS, save
import json

for game in TARGETS:
    files=json.loads((ROOT/"private"/(game+".json")).read_text())["files"]
    names=sorted(files)
    save("reports/A4-"+game+".json", dict(
        profile=game,
        loose_candidates=[n for n in names if n.endswith((".mmx",".mmp",".map",".mpr",".yro",".yrm"))],
        campaign_archives=[n for n in names if n.startswith("maps") and n.endswith(".mix")],
        skirmish_archives=[n for n in names if n.startswith("multi") and n.endswith(".mix")]))

# These are leads for D2, not proof of a playable start.
from inventory import files as fat_files, IMAGES
import re
with (IMAGES/"yuri.img").open("rb") as f:
    for path,_,size,chunks in fat_files(f,{}):
        if path.lower().endswith("/_battlera2.ini"):
            data=b"".join(chunks)[:size]
            candidates=re.findall(rb"(?im)^Scenario=((?:all|sov|trn)\d\d[a-z]\.map)",data)
            save("reports/A4-ra2-tasks.json",{"source":"YR editor _battleRA2.ini",
                "candidates":sorted({s.decode().lower() for s in candidates})})
        if path.lower().endswith("/gamemd.exe"):
            data=b"".join(chunks)[:size]
            candidates=re.findall(rb"(?i)(?:all|sov)\d\dmd",data)
            save("reports/A4-yuri-tasks.json",{"source":"gamemd.exe labels",
                "candidates":sorted({s.decode().lower() for s in candidates})})
