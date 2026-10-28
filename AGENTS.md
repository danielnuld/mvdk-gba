# Handoff for Codex (and any agent continuing the work)

Decompilation of *Mario vs. Donkey Kong* (GBA) to C that agbcc compiles to the exact ROM (`make compare` →
`mvdk.gba: OK`). Read README.md, then **docs/agbcc.md** (patterns: ROM asm shape → C that gives it; the Phase 5 table
at the end is the newest and most useful).

## State (2026-10-27)

- 1816/1831 functions (99.18 %), 94.84 % of bytes (round 19 fully merged). `python3 tools/progress.py` prints it.
- 13 drafts left in `src/nonmatching/<func>.c`, each with a `/* NONMATCHING: ... */` note: what still differs and
  what was already tried. Read the note before working on one; don't repeat failed attempts.
- `tools/agents/nmdiff.txt`: diff size of every draft, smallest first (regenerate with `tools/agents/nmdiff.sh`).
- Rounds 3-19 done (see `git log`). Most round 11-19 matches use code-free empty-`asm` tricks (tricks.txt): empty
  `asm("" :: "r"(x))` / `asm("" : "+r"(x))` and address-taken labels are now the main levers (docs/agbcc.md Phase 5).
  Use `agbcc -dg -dl` dumps to read allocation priorities instead of searching blindly. The 3 pinned functions
  (pinned.txt) resisted every pin-free form tried.
- Round 20 was cancelled (no changes); work now follows the **Low-token strategy** below (user decision: token
  cost). `make nonmatching` gives a ROM that runs all 13 drafts; the user play-tested the first 3 levels: OK.
- **Where we stopped (2026-10-27):** a first 30-min run of `tools/agents/search.py` (stopped by the user) lowered
  sub_080035C0 242 → 110 and sub_08072368 198 → 100, sub_08028E44 34 → 32, sub_08033824 unchanged. Those best
  variants are only in WSL `/root/search/scratch/search/<func>.best.c` (not in the repo, unreviewed: they may
  contain asm uses of variables before their first set, which fake gains). **Next:** review those two best.c
  files by hand, keep only legitimate edits in the drafts (check.py / fulldiff.py), then decide whether to run
  longer searches. If /root/search is gone, re-run search.py (it is cheap: no tokens).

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
- `make nonmatching` (in the build dir): build/mvdk_nm.gba, a playable ROM that also runs the src/nonmatching drafts
  (jump at each original's start to the draft's code after the ROM content; not byte-identical; first 3 levels
  play-tested OK 2026-10-27).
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
  Code-free tricks (unused inline, dead branch, dead `&sym + n` statements, empty `asm("")` statements and
  address-taken labels; accepted by the user 2026-10-27) are accepted but listed in
  `tools/agents/tricks.txt`.
- Never commit `baserom.gba` or anything extracted from it.
- A function's size in symbols.txt must include its final literal pool (check.py OK but compare fails otherwise).
- Long builds: run them in the foreground; the machine is short on memory.
- New patterns learned → add rows to the Phase 5 table of docs/agbcc.md.

## Low-token strategy (from 2026-10-27, user decision)

Agent rounds cost ~1.2M tokens for ~2 matches, so they stopped after round 20 was cancelled. Now:
- `tools/agents/search.py <func> <draft.c> <hours>` (WSL, in a repo copy such as `/root/search`): unattended
  random search over code-free edits (empty asms, fillers, do-while(0)); no tokens. Results in
  `scratch/search/<func>.{log,best.c,match.c}`. Review every kept edit by hand before using it.
- Search targets: the drafts closest after register normalisation (sub_080035C0, sub_08028E44, sub_08072368,
  sub_08033824). At most one LLM agent at a time, only to set up a search or finish a near match.
- Parked (hundreds of lines each, no agent work until a concrete idea): sub_0800CF44, sub_08004634,
  sub_080091A8, sub_0800991C, sub_0806E594.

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
