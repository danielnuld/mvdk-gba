#!/bin/sh
# Ghidra's C drafts of every function (tools/ghidra/DraftAll.py) into build/drafts/<name>.c: derived from the ROM,
# never committed. Run from the repo root in WSL; GHIDRA defaults to /root/ghidra (11.2.1). Takes minutes.
set -e
GHIDRA=${GHIDRA:-/root/ghidra}
P=$(mktemp -d)
"$GHIDRA/support/analyzeHeadless" "$P" mvdk -import baserom.gba \
    -processor ARM:LE:32:v4t -loader BinaryLoader -loader-baseAddr 0x08000000 -noanalysis \
    -scriptPath "$(pwd)/tools/ghidra" -postScript DraftAll.py "$(pwd)/symbols.txt" "$(pwd)/build/drafts" \
    -deleteProject 2>&1 | grep -E 'drafts:|ERROR|Exception' || true
rm -rf "$P"
