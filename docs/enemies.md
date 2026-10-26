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

What the matched C shows. Names of the in-game objects are guesses until each is watched in the emulator.

Most typed objects share one shape: an init (called by sub_080394A8) copies an animation entry from the type's own
table of 0x38-byte entries into the object and its OAM entry, and installs two callbacks, xA4 (update) and xA8
(post-update / draw). Each table entry carries per-state function pointers: +0x2C on the switch, +0x30 called by xA4,
+0x34 called by xA8. `sub_0804A644(p, anim, flip, palette, table)` (or sub_0804A748 for the boss-style types) switches
state; states pick the next one from distances to a target, timers (x54), the frame-end flag (x0C & 1) and hit bits.

| Type | Code | What it does |
|---|---|---|
| 0x07 | obj_07 (table 0x080B5F80, palette byte 0x03000386) | Follows a leader point (0x03000368): walks toward it beyond 60 px, turns at 24 px, idles within 12 px, climbs when it is 32 px above; random action at most 5 times in a row (x3A); hit (x35 pending: sub_0802BC64, sound 0x45); landing picks anim by fall speed x50 (> 0x9100 = fatal). Registers in the off-screen-marker list 0x03001BB0. Walks in a chain with the others of its kind (x0A = index in the list) toward a goal; counts arrivals in 0x03001BA0. Likely the Mini-Mario toys |
| 0x08 | obj_08 | Small helpers next to type 7 |
| 0x09 | obj_09 (table 0x080B77F4, palette 0x030003AD) | Same chase/idle/turn logic as type 7 against target 0x03000398; spawns a companion (0x03001964) that follows 12 px ahead (1 px/frame, 3 when > 5 px away); blink timer up to 0x12B frames |
| 0x0B | obj_0b | Three identical inits differing only in start anim and palette (0x03000420..422); a per-frame check (sub_08057E54) shared with types 0x14/0x16; sprite pieces drawn by DMA3 |
| 0x0C | obj_0c | Slides: scrolls by 0x03000444 (±0x5000) from its +0x34 speed; three-state update; stomp / hit by types 0x9E/0x9F and a death sequence; tick-and-respawn timers spawning 0x6E / 0xBC |
| 0x0D | obj_0d | Init variants by anim slot, palette and flip; hit/stomp checker shared by its states; animation slots stepped in 0x03001D20 |
| 0x14 | obj_14 | Three followers (ids 0..2, objects 0xB1..0xB6) in per-id arrays at 0x03000550..; steered toward a target with a velocity table, clamped and bobbing |
| 0x15 | obj_15 | Same shape as 0x0B/0x0C; a three-state action scrolling 0x0300069C by 0x110 per frame toward the player |
| 0x16, 0x18 | obj_16, obj_18 | Boss-style objects driven by one state struct (pointer at 0x030006E0, include/obj18.h); action list of 0x28-byte entries at +0x6C |
| 0x1A..0x1C | obj_1a..obj_1c | One family: own animation tables, slots +0x40..0x42 / +0x44..0x4C / +0x54..0x5C of the 0x030006E0 struct |
| 0x20..0x23, 0x27 | obj_20.., obj_27 | Slots 9, 6, 7, 8 of the 0x28-byte table at *0x030006E0 + 0x6C (include/gameworld.h, obj20.h); 0x20 has two variants (0x87 or not) |
| 0x19 | obj_19 | A boss-like fight with two actors (ctx x08, x0C, both type 7) and a script of steps (opcodes 0..10); ctx struct behind 0x030006E4 (include/obj19ctx.h, src/obj_19/obj19.h) |

Not object code, though inside these ranges:

- 0x08053A70–0x0805744C (`scene`): the level intro and retry screens, installed as callbacks in 0x030009F4/F8;
  0x50-byte layer structs filled and animated by keyframe tables.
- 0x0806E024–0x08071338: HUD/banner drawing and a screen-message system (8 effect slots at 0x03000760, a
  table-driven state machine over 0x18-byte entries at 0x03001E50).
- 0x08071338 onward (`sound`): the game's sound layer (sub_08071990 plays an effect and returns a handle,
  sub_08071D28 pans, sub_08071D9C stops).
