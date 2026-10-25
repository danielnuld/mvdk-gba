#ifndef PLAYER_H
#define PLAYER_H

#include "global.h"

/* a GBA OAM entry (attr0..2 + the affine parameter slot) */
struct OamData {
    u32 y:8;
    u32 affineMode:2;
    u32 objMode:2;
    u32 mosaic:1;
    u32 bpp:1;
    u32 shape:2;
    u32 x:9;
    u32 matrixNum:3;
    u32 hFlip:1;
    u32 vFlip:1;
    u32 size:2;
    u16 tileNum:10;
    u16 priority:2;
    u16 paletteNum:4;
    u16 affineParam;
};

/* Mario's object (0x030034F4 while playing; gPlayer points at it): fields from the watch of what the player group
 * reads and writes (tools/structgen.py), named as they are understood; xNN: not yet (NN: the offset). */
struct Player {
    u16 x00;  /* written by 11: sub_080394A8, sub_08039C44, sub_0803A884, sub_0803AA74, sub_ */
    u8 x02;  /* written by 7: sub_080394A8, sub_08039C44, sub_0803CE1C, sub_0803D64C, sub_ */
    u8 x03;  /* written by 2: sub_0803DBF0, sub_0803DD20 */
    s16 x04;  /* written by 5: sub_080394A8, sub_08039C44, sub_0803C650, sub_0803D96C, sub_ */
    u16 x06;  /* written by 1: sub_080394A8 */
    u16 x08;  /* written by 5: sub_080394A8, sub_0803AA74, sub_0803D800, sub_0803D96C, sub_ */
    u8 x0A;  /* written by 1: sub_0803ED98 */
    s8 x0B;  /* written by 2: sub_080394A8, sub_08039C44 */
    u8 x0C;  /* written by 9: sub_080394A8, sub_08039C44, sub_0803A884, sub_0803AA74, sub_ */
    u8 x0D;  /* written by 1: sub_080394A8 */
    u8 x0E;  /* written by 1: sub_0803B4BC */
    u8 x0F;  /* written by 1: sub_08039C44 */
    u32 x10;  /* written by 1: sub_080394A8 */
    u32 x14;  /* written by 1: sub_080394A8 */
    u32 x18;  /* written by 1: sub_0803DD20 */
    u32 x1C;  /* written by 1: sub_0803DD20 */
    s32 x;  /* +20: X, 8.8 fixed point (pixels << 8) */
    s32 y;  /* +24: Y, 8.8 fixed point */
    u32 x28;  /* written by 1: sub_080394A8 */
    u32 x2C;  /* written by 1: sub_080394A8 */
    s16 x30;  /* written by 4: sub_08039C44, sub_0803D800, sub_0803D96C, sub_0803DD20 */
    s16 x32;  /* written by 4: sub_08039C44, sub_0803D800, sub_0803D96C, sub_0803DD20 */
    u8 x34;  /* written by 1: sub_080394A8 */
    u8 x35;  /* sub_080497A0: n+1 of a pending sub_0802BC64(n, 1), 0 = none */
    u16 x36;  /* written by 3: sub_080394A8, sub_08039C44, sub_0803DD20 */
    u8 pad_38[0x2];
    u16 x3A;  /* sub_0803C650: the hit entry value (+2) when the entry has flag 0x1000000 */
    u8 x3C;  /* written by 2: sub_0803DBF0, sub_0803DD20 */
    u8 x3D;  /* written by 2: sub_080394A8, sub_0803DD20 */
    u8 x3E;  /* written in sub_0803AA74 */
    u8 x3F;  /* sub_0803C650: the hit entry index, same case */
    s8 x40;  /* written by 4: sub_0803D800, sub_0803D96C, sub_0803DD20, sub_0803ED98 */
    u8 x41;  /* sub_080480CC: added to the action +0C, x54 >= that; sub_0803E69C sets 12/5/20 on its 0x9B objects */
    u8 x42;  /* written by 1: sub_08039C44 */
    s8 x43;  /* written by 2: sub_080394A8, sub_0803ED98 */
    u16 x44;  /* written by 1: sub_080394A8 */
    u16 x46;  /* read by 1: sub_08039C44 */
    u32 x48;  /* written by 2: sub_080394A8, sub_0803B738 */
    s32 x4C;  /* written by 4: sub_080394A8, sub_08039C44, sub_0803DD20, sub_0803ED98 */
    u32 x50;  /* written by 6: sub_080394A8, sub_0803A884, sub_0803D800, sub_0803D96C, sub_ */
    s16 x54;  /* written by 3: sub_08039C44, sub_0803D96C, sub_0803DD20 */
    u16 x56;  /* written by 2: sub_0803CE1C, sub_0803DD20 */
    u16 x58;  /* written by 2: sub_0803CE1C, sub_0803DD20 */
    u16 x5A;  /* written by 2: sub_0803CE1C, sub_0803DD20 */
    u32 x5C;  /* written by 7: sub_080394A8, sub_08039C44, sub_0803AA74, sub_0803C650, sub_ */
    u32 x60;  /* written by 6: sub_080394A8, sub_0803AA74, sub_0803C650, sub_0803D800, sub_ */
    u32 x64;  /* written by 3: sub_080394A8, sub_0803B4BC, sub_0803DD20 */
    u32 hitbox;  /* +68: his hitbox (s16 offsets at +4, +6): the box below = x/y + those + x30/x32 */
    s32 boxLeft;  /* +6C: his collision box this frame, 8.8 (main loop, sub_08039C44) */
    s32 boxTop;  /* +70 */
    s32 boxRight;  /* +74 */
    s32 boxBottom;  /* +78 */
    struct OamData oam;  /* +7C: his OAM entry (sub_0803E128: copied from the frame, then x/y/palette set) */
    u32 x84;  /* written by 12: sub_080394A8, sub_08039C44, sub_0803A884, sub_0803AA74, sub_ */
    u32 x88;  /* written by 7: sub_080394A8, sub_08039C44, sub_0803CE1C, sub_0803D64C, sub_ */
    u32 x8C;  /* written by 2: sub_080394A8, sub_0803ED98 */
    s16 x90;  /* sub_0803C2A0: a timer (++ each frame up to 0x1A3) */
    s16 x92;  /* sub_0803C2A0: blink counter (palette toggles every 20/10/4 frames) */
    u32 x94;  /* written by 3: sub_080394A8, sub_0803CE1C, sub_0803ED98 */
    u8 x98;  /* written by 4: sub_080394A8, sub_08039C44, sub_0803AA74, sub_0803CB28 */
    u8 x99;  /* written by 4: sub_080394A8, sub_0803C650, sub_0803CB28, sub_0803D248 */
    u16 x9A;  /* written by 3: sub_080394A8, sub_08039C44, sub_0803AA74 */
    u32 x9C;  /* written by 1: sub_08039C44 */
    u32 xA0;  /* written by 1: sub_080394A8 */
    u32 xA4;  /* written by 2: sub_080394A8, sub_08039C44 */
    u32 xA8;  /* written by 2: sub_080394A8, sub_0803AA74 */
    u32 xAC;  /* written by 1: sub_080394A8 */
};

extern struct Player *gPlayer;  /* 0x03001940 */
extern u16 gKeysHeld;           /* 0x030012E0: KEYINPUT inverted, A..L as bits 0..9 (sub_080331FC) */
extern u16 gKeysPressed;        /* 0x030012E8: those down this frame and not the last */

#endif
