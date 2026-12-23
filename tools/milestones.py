"""Compare a normalized JSON event list to the pinned startup profile."""
import json,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]


def expected(game, media):
    if game not in ("ra2","yuri") or media not in ("video","skip"):
        raise ValueError("unknown profile")
    profile=json.loads((ROOT/"profiles"/(game+".json")).read_text())
    return ["image:"+profile["sha256"],"imports","entry:"+profile["entry_va"],
            "window","ddraw","primary","frame","video:"+media,"dialog:226",
            "press:1667","dialog:256"]


def verify(game,media,events):
    order=expected(game,media)
    i=0
    for event in events:
        if i==len(order):
            break
        if event==order[i]:
            i+=1
        elif event!="frame" or i<=order.index("frame"):
            raise ValueError(f"expected {order[i]}, got {event}")
    if i<len(order):
        raise ValueError("missing "+order[i])


if __name__=="__main__":
    verify(sys.argv[1],sys.argv[2],json.loads(Path(sys.argv[3]).read_text()))
