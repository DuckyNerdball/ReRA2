from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"tools"))
from milestones import expected,verify

for game in ("ra2","yuri"):
    for mode in ("video","skip"):
        seq=expected(game,mode)
        verify(game,mode,seq[:7]+["frame"]+seq[7:])
        for bad in (seq[:-1],seq[:5]+seq[6:],seq[:5]+seq[6:7]+seq[5:6]+seq[7:],
                    ["image:other"]+seq[1:],seq[:7]+["video:bad"]+seq[8:]):
            try:
                verify(game,mode,bad)
            except ValueError:
                continue
            raise AssertionError(bad)
print("4 startup paths, 20 negative cases passed")
