Base 70da497. Run ../RecompCore/build/venv/bin/python tests/files.py
after A1 (private manifests for 8d90e2eeb423 and c52643ab9c28).
Both write and restart passed with original MIX ranges and INIs,
case-insensitive enumeration, read-only resources, isolated save data
and shared music preference. python3 tests/browser.py also passed
OPFS reopen and both GPU frames in Chrome.

Host API expects serialized operations and installation-relative Blob
entries. The initial writable set is INI/SAV up to 64 MiB per file.
Guest Win32 import dispatch and engine save format checks remain open.
