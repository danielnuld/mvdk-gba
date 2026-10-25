# Enemies and objects (phase 4)

Enemies are objects like Mario (docs/player.md): a slot in the 20-object array, a type, and a descriptor whose
animation table carries the speed tables and the actions. There is no per-enemy update function: the object system
(player group) runs every object the same way, and what makes an enemy different is its data plus the actions' check
functions.

## Types and descriptors

`sub_08038D1C(type)` finds the descriptor (0x24 bytes, +4 = type) in two tables:

| Table | Where | What |
|---|---|---|
| common | 0x08706FC8, 16 entries | Mario (0x00) and the types every level has (0x01..0x17, 0x31) |
| per world | 0x080B512C, 12-byte entries {table, ?, count}, picked by gUnk_03000B90 +0x12 (mode 4: 0x080B5174, mode 5: 0x080B5180) | the world's own types; each set starts with a type that has an init (0x0B, 0x0C, 0x0D, 0x14, 0x15, 0x16, 0x18, 0x19) |

`python3 tools/objtypes.py` lists them (about 160 descriptors); `--funcs` lists each check function with the types that use
it.

## Where the code is

| Range | Group | What |
|---|---|---|
| 0x080394A8–0x0803F4B0 | player | the object system (matched, phase 3) |
| 0x0803F4B0–0x0804ADB8 | player, actions | the actions' check functions: 78 used only by Mario, the rest shared by several types |
| 0x0804ADB8–0x08072000 | obj_NN | one file per type with an init (sub_080394A8 calls 18 of them); a file's range is from its init to the next one |

The obj_NN ranges come from the inits' addresses, so a file boundary can be off by a few functions; it only matters
for where the C goes, not for matching.

`tools/graph.py` (run in the WSL build dir) prints the call graph with each function's literal-pool function pointers
and the ROM data words that point at it; that is how the check functions were found (+24 of the 0x28-byte actions).

## Per type

Filled in as each group is matched: states, transitions, speeds, timers.
