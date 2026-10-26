# Agent workflow

How the decompilation is run with parallel agents (each one a private copy of the repo in WSL `/root/agentN`).

1. `bash tools/build.sh` (Windows repo → `/root/mvdk-gba-build`, `make compare`).
2. For each agent: `rm -rf /root/agentN; cp -r /root/mvdk-gba-build /root/agentN; mkdir /root/agentN/scratch`.
3. The agent writes `src/<group>/<func>.c` (or `src/nonmatching/<func>.c` with a `/* NONMATCHING: ... */` note) and keeps
   `make compare` OK in its copy. Prompts: read docs/agbcc.md first, `tools/show.py`, `tools/check.py`, `tools/fulldiff.py`.
4. `bash tools/agents/merge2.sh N` (in WSL) brings agent N's work into the repo: only C files that pass check.py and are
   not already in the repo (a hand-written version replaces one in `src/auto/`), new nonmatching drafts, new headers, new
   data symbols; then builds and prints progress. Function-symbol changes, player.h changes and *improved* drafts of
   existing near-misses are applied by hand (copy each agent's own drafts by name; never bulk-copy an agent's
   src/nonmatching: its copies of other functions are stale).
5. Commit with Daniel's identity, no attribution.

Other scripts:

- `nmdiff.sh` — diff size of every `src/nonmatching` file (`nmdiff.txt`, smallest first): pick near-miss rounds from it.
- `autosync.sh` — run `tools/autodraft.py --write` (Ghidra drafts compiled as-is, no LLM) and copy the matches to `src/auto/`.
- `flashmove.sh` — try near-misses under `src/flash/` (the AGB SDK flash library is built at -O1).

Model choice: Sonnet for first passes (batches of ~5 KB in ROM order, short time boxes, 10-line reports); Opus for
near-misses and functions over ~1 KB.
