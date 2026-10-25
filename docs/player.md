# Mario and the objects (player group, 0x080394A8–0x0803F4B0)

The group also has 78 check functions in 0x0803F4B0–0x0804ADB8 used only by Mario's actions (+24, see
docs/enemies.md); phase 3 matched the object system, not those.

Mario is not special: he is slot 0 of the game's object array, and the 37 functions of the player group are the object
system every actor goes through (spawn, animation, collision, OAM). What follows is what the matched C shows; field
names in include/player.h are still offsets (`xNN`) until each is certain.

## Where things are

| Address | What |
|---|---|
| 0x030034F4 | `struct Player[20]`, 0xB0 bytes each (slots 0..0x13) |
| 0x03001940 | `gPlayer`: pointer to that array |
| 0x030012E0 / 0x030012E8 | buttons held / pressed this frame (written by sub_080331FC) |
| 0x03000EA0 | shadow OAM (8-byte entries) |
| 0x030009C0 | game mode (s32: 2, 5, 0xA, 0xD seen) |
| 0x030019AC | a `struct Player *` (another object Mario interacts with) |
| 0x080B51D8, 0x080B51F8 | `const s16` tables |
| sub_08007B58 | top loop; sub_08039C44 is the gameplay frame |

## struct Player (0xB0)

| Off | Type | Meaning |
|---|---|---|
| +00 | u8 | object type |
| +02 / +03 | u8 | frame index / frame count of the current animation |
| +04 | s16 | current animation id |
| +06 | u16 | the type's animation count |
| +08 | u16 | timer; index into the descriptor's speed tables |
| +0B, +40, +43 | s8 | compared with -1 (+43 = -1 at spawn); +0A is a copy of +40 when +40 <= 1 |
| +0C | u8 | flags: 0x80, 8, 4, 2, 1; bits 0x10/0x20 are a 2-bit mode; masked with 0xB1 / 0xCF |
| +0D | u8 | 1 at spawn |
| +10/+14, +28/+2C | | copies of the spawn x and y (+14 used as s32, `>> 8`) |
| +20 / +24 | s32 | x / y, 8.8 fixed point |
| +30 / +32 | s16 | X / Y speed; +32 is added to +50 each frame |
| +3A | u16 | the chosen action's +02 |
| +3C | u8 | frame timer (reloaded from the frame's duration) |
| +3D | u8 | the object's own slot |
| +3E / +3F | u8 | written with the chosen action / its index in +84's list |
| +44 | | from the descriptor +0C |
| +46 | u16 | result of sub_08031740 |
| +48 / +4C | s32 | linked object slot, -1 = none (gPlayer[x48].x48 links back) |
| +50 | | velocity accumulator |
| +54 | s16 | compared > 5 / > 10 |
| +5C | u32 | bit 0x40000000 freezes the animation |
| +60 | u32 | flags 0x100, 0x200, 0x20000000 |
| +64 | s16 * | hitbox {top, bottom, left, right}, relative to x/y; points into the descriptor at +14 |
| +6C..+78 | | collision box, 8.8 |
| +7C | struct OamData | the object's OAM entry (y, x:9, h/v flip, palette) |
| +84 | | action list (see below) |
| +88 | | frame table, 0x24 bytes per frame |
| +8C, +94 | | OAM template / from the animation entry |
| +90 / +92 | s16 | timer (up to 0x1A3) / blink counter (palette toggles every 20/10/4 frames) |
| +98 | u8 | slot in use |
| +99 / +9A | u8 | 1 / 0 at spawn; +9A bit 0 = skip |
| +A8 | void (*)(struct Player *) | optional update override |
| +AC | | from the descriptor +20 |

## Spawn: sub_080394A8

`u8 spawn(u8 slot, u8 type, u16 anim, u16 x, u16 y)` returns the slot or 0xFF. It finds the first slot with x98 == 0,
gets the type's descriptor from `sub_08038D1C(type)` and fills the object from it. It then calls the type's own init
(18 of them: sub_0804ADB8, sub_0804FCBC, ...), each `(obj, obj, type, slot, desc)`.

Type descriptor: +0 animation table (0x18-byte entries {action list, frames, OAM template, +0C}), +6 palette,
+8 default animation, +0A animation count, +0C, +14 hitbox s16[4], +1C/+1E x/y offsets, +20.

## Animation

A frame is 0x24 bytes: +1 duration, +2 s8 x offset, +3 y offset, +8 flags (4 = loop, 0x10/0x20 = affine),
+1A..+20 affine parameters. sub_0803CD7C puts the OAM x/y from the position plus the frame's offsets;
sub_0803E128 copies the frame's OAM entry and then sets x/y/palette.

## Actions (the state machine)

+84 points to a list: +0 count, +3 frame count, +8/+0C flag words (0x1000000, 0x10000, 0x4000, 0x400), +14 u16,
+18/+1C `s16 *` speed tables (indexed by +08, give +30/+32), +20 hitbox, +24 an array of 0x28-byte actions.

An action: +00 type (0x25, 0x93, 0x96, 0x97, 0xDE), +02 s16 animation id, +0B, +10, +12/+14 or +16/+18 offsets,
+1C/+20 flag words (0x20, 0x10, 0x400000, 0x100800 / 0x200800 = facing), +24 `u8 (*check)(struct Player *, action *)`.
The game builds one on the stack (memset 0x28) and passes it to sub_0803ED98 (switch animation) or sub_0803E84C.

sub_0803B738 (2920 bytes) is the big per-object action dispatcher, returning 1 or -1.

## Calls seen everywhere

- `sub_08071990(id, 8, 0x10, 0x40, 0, 0x80, 0)`: plays a sound effect (ids 0x6A, 0x78, 0x80, 0x81)
- `sub_08071E14(id)`
- `sub_0804138C(type, dir, x_px, y_px)`: spawns an effect
- `sub_080066FC(box, dx, dy, ...)`: tile collision, result `& 0x7F`
- `sub_08038DF4(...)`: spawn-like, returns a slot

## Motion is table-driven (tools/motion.py)

There are no speed, gravity or jump constants in the code: every animation's action list carries two `s16` tables, +18
(X) and +1C (Y), one entry per frame, indexed by the object's +08 timer, in 8.8 px per frame (positive Y = up). The
object moves by the current animation's entry each frame; changing animation (sub_0803ED98) changes the motion.

Mario is type 0: descriptor 0x08706FC8, 649 animations, table 0x086EE9D4, hitbox (8.8) {9, 32, 11, 21} px. From his
tables (`python3 tools/motion.py 08706FC8`):

- gravity is the same everywhere: each Y table steps by -41 (0.16 px/frame²), down to -896 (3.5 px/frame) falling
- walking (0x23E): X 272 (1.06 px/frame), 15-frame cycle; falling (0x55): X 259, Y -28 stepping to -896
- jumps are per-animation curves (rise in px / frames to the apex): 20 / 16 (many, X 259), 24 / 17 (0x14),
  32 / 20 (0x13), 48.9 / 25 (9..0x10, X 250), and a series 36.9 .. 84.9 / 21..33 in 8 px steps (0x24E..0x262)

Which jump is which move is not labelled yet: that needs each animation watched in the emulator.

`python3 tools/motion.py <descriptor> --header NAME` writes the tables as a C header for the PS2 port (ROM data:
generate it into the port's ignored data dir, never commit it).
