Base fd13cbb, input profiles/yuri.json (7b8a068535d6), Core 3e9778a.
Run ../RecompCore/build/venv/bin/python tools/boot.py twice and compare
shasum -a 256 build/yuri/*. Both runs matched (C++ ea38f35d2692,
Wasm 5a36a6ed61c1). Node checked two invocations per build, ESP,
return address and dispatch through the original IAT slot.

Expected and observed first unresolved call from 0x7cd80f at 0x7cd835
via 0x7e1288 to KERNEL32.dll!GetVersion. Only the entry block is
translated. The slot itself identifies the import in this diagnostic runtime.
C3 needs the continuation, PE memory and host implementations.
