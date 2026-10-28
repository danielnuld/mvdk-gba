# Handoff for Codex (and any agent continuing the work)

Decompilation of *Mario vs. Donkey Kong* (GBA) to C that agbcc compiles to the exact ROM (`make compare` →
`mvdk.gba: OK`). Read README.md, then **docs/agbcc.md** (patterns: ROM asm shape → C that gives it; the Phase 5 table
at the end is the newest and most useful).

## State (2026-10-27)

- 1782/1831 functions (97.32 %), 90.50 % of bytes (round 11 fully merged). `python3 tools/progress.py` prints it.
- 48 drafts left in `src/nonmatching/<func>.c`, each with a `/* NONMATCHING: ... */` note: what still differs and
  what was already tried. Read the note before working on one; don't repeat failed attempts.
- `tools/agents/nmdiff.txt`: diff size of every draft, smallest first (regenerate with `tools/agents/nmdiff.sh`).
- Rounds 3-11 done (see `git log`). Round 11's 7 matches all use code-free empty-`asm` tricks (tricks.txt): empty
  `asm("" :: "r"(x))` / `asm("" : "+r"(x))` and address-taken labels are now the main levers (docs/agbcc.md Phase 5).
  **Next:** work the drafts smallest first (nmdiff.txt is current); several large drafts (sub_08005958,
  sub_080311FC, sub_08030408, sub_0803095C, sub_0803393C, sub_08053CD0, sub_08008DA0, sub_08033824, sub_08028E44,
  sub_0802E888, sub_08033AD8) were not attempted in round 11. The 3 pinned functions (pinned.txt) resisted every
  pin-free form tried (CSE folds the constant).

## Environment

Windows repo at `D:\mvdk-gba` (= `/mnt/d/mvdk-gba` in WSL). Build and tools run in WSL (Ubuntu, root), on a copy:

```
wsl.exe -d Ubuntu -u root -e sh /mnt/d/mvdk-gba/tools/build.sh compare      # rsync repo -> /root/mvdk-gba-build, make
wsl.exe -d Ubuntu -u root -e bash -c 'cd /root/mvdk-gba-build && python3 tools/check.py sub_X src/nonmatching/sub_X.c'
```

To try variants, keep scratch copies in `/root/scratch/` (not inside `/root/mvdk-gba-build`: build.sh's
`rsync --delete` wipes anything not in the repo) and pass their path to check.py (drafts with a relative `#include "../x/y.h"` only compile from their own
directory); or edit the draft in the Windows
repo and re-run build.sh to sync. Tools (WSL, repo root):

- `python3 tools/show.py <func>`: ROM asm, literal pool, Ghidra draft.
- `python3 tools/check.py <func> <file.c>`: exact match test; prints the first difference.
- `python3 tools/fulldiff.py <func> <file.c> | grep -c '^[-+][a-z]'`: whole-function diff size (0 also when the file
  fails to compile: confirm with check.py).
- `python3 tools/permute.py <func> <file.c> --time N`: permuter; its "better" outputs usually change behaviour: discard those.

## Per function

1. Read the NONMATCHING note, `show.py`, and matched siblings in `src/` (similar code often has the exact forms).
2. Iterate with check.py / fulldiff.py. Key levers (all in docs/agbcc.md): `do { ... } while (0)` around a set/use to
   raise a variable's register priority; goto loops; block-scoped locals and integer bases; `static inline` helpers
   with their own locals; extern symbols instead of numeric ROM addresses; declaration order for stack slots.
3. Matched → move to `src/<group>/<func>.c` (group from round8.txt), remove the NONMATCHING note, run
   `tools/build.sh compare` → must print `mvdk.gba: OK`. Not matched → keep the improved draft in src/nonmatching with
   an updated note (must still compile).
4. Commit after each match or a few drafts. Message style: `near-miss round 8: sub_X match`.

## Rules

- **Commits are the user's**: author Daniel Noé (git config already set). **No** `Co-Authored-By`, no "Generated with",
  no mention of Claude, Codex, OpenAI or any AI in commits, PRs or code comments.
- `register T x asm("rN")` pins: last resort only. Every pinned match must be listed in `tools/agents/pinned.txt`
  (to be retired if pins are dropped); `git grep -l 'asm("r' -- src ':!src/nonmatching'` must equal that list.
  Code-free renumbering tricks (unused inline, dead branch, dead `&sym + n` statements) are accepted but listed in
  `tools/agents/tricks.txt`.
- Never commit `baserom.gba` or anything extracted from it.
- A function's size in symbols.txt must include its final literal pool (check.py OK but compare fails otherwise).
- Long builds: run them in the foreground; the machine is short on memory.
- New patterns learned → add rows to the Phase 5 table of docs/agbcc.md.

## Round 12 in flight

Round 12 (`tools/agents/round12.txt`, the 39 drafts under 400 diff lines) was started with 6 agents in `/root/agentN`.
If `git log` has no "round 12: agent N" commit for some N, merge that agent as below, check its matches, commit
(also copy the agent's new tools/agents/tricks.txt lines by hand).

## Merging a parallel round

With agents in `/root/agentN` (one per line N of a round list), merge each one in the foreground and commit:

```
wsl.exe -d Ubuntu -u root -e bash /mnt/d/mvdk-gba/tools/agents/mergesome.sh /mnt/d/mvdk-gba/tools/agents/<list> N
```

merge2.sh never overwrites an existing matched file: an agent's pin-free version of a pinned function must be copied
by hand (then remove it from pinned.txt). Check an agent's claimed match exists and passes check.py before trusting it.

## Parallel workflow (optional)

tools/agents/README.md describes the multi-agent rounds used so far (copies in `/root/agentN`, `mergesome.sh` /
`merge2.sh` to merge them). A single agent can ignore it and work directly as above.
