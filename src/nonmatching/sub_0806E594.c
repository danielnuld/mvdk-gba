/* NONMATCHING: structure follows the ROM (DMA pairs, 0x10/4/8/2/1 branches, item loop) but register allocation differs (ROM spills tileNum and the HUD struct address to the stack and keeps the DMA constants in r8/r6/r5; frame 0x1c vs 0x14); W (gUnk_03001DF4) needs volatile to be reloaded like the ROM. Item loop: the ROM computes the row pointer once in the loop test and reuses it in the body (comma form below)
 * with ((B74 + 1) >> 1) evaluated before B58 * 7; that took the diff from 845 to 602 lines. Left: ROM spills
 * tileNum (sp+8) and keeps gUnk_0812D030 in r8 (ours: tileNum in r8, the constant reloaded); a function-scope dma
 * pointer like sub_0806E024 or a non-volatile W make it worse.
 * Round 15 (602 -> 550 raw; 640 -> 416 with literal-pool offsets / branch targets normalised): the item-loop row
 * base is `({ struct Group *gr = gUnk_08B2D578; asm("" : "+r"(gr)); &gr[...]; })` so loop.c hoists it (r6, as in
 * the ROM; plain forms keep the constant life 1 = "not desirable"), which also fixes the big block-order hunk;
 * operand order of the y sums follows the ROM address order (`x88 + 8 + x98`, `x88 + 0x10 + x98`, `x88 + 0x22 +
 * x96`, `x88 + x98`, `0x2C + x88`, `DF8 + E08`). Left: the ROM also hoists &x8E (r5, from the HUD register) but
 * with the asm the loop has 47 insns and the HUD/x8E movable is "not desirable" (moved at 45, form without gr); with
 * that 7th callee-saved pseudo the ROM spills tileNum (sp+8). The HUD address is one spilled pseudo per block
 * (spill slot 0xc shared); a function-wide `h` pointer, the base in the for init: worse. Tail `E0A - (1724 - 0x28)`
 * folds to `(E0A + 0x28) - 1724` (ROM keeps the subtraction); s32/u16/asm temps: worse.
 * Round 16 (550 -> 488 raw, normalised 378 -> 152): gUnk_0812D030 (source of the two 0x10-case DMA pairs) through
 * `u8 *s30 = gUnk_0812D030; asm("" : "+r"(s30));` becomes one pseudo in r8 as in the ROM, and tileNum is now spilled
 * to sp+8 like the ROM (without the asm it stays a pool constant: no change). Left: the entry HUD address (ROM: r1,
 * stored to sp+0xc and reused from r1 in the next block; ours r8/sb, no spill), frame 0x18 vs 0x14 (the tail's
 * `1724 - 0x38` temp at sp+0x14 vs 0x10), most of the remaining raw diff is pool offsets. A function-wide
 * `struct HudState *h` on top of this spills h to sp+0xc but is worse (598 raw, normalised 146; with asm "+r": 629).
 * Round 17: the ROM entry is two pseudos: the constant &gUnk_03001D70 in r1 (reused by the x90/x94 tests in the
 * next blocks) and a copy of it spilled to sp+0xc (str r1 after the DF4 load) used by everything later. Function-wide
 * h with direct gUnk_03001D70 tests: 598 (no asm, h then is the constant itself, reloaded from sp+0xc in the tests);
 * with asm("" : "+r"(h)) at its init the split appears (tests use a separate r1 load) but the copy is loaded first
 * and the frame grows to 0x30 (640, normalised 162); also the x94 tests direct: 585/217. Unchanged.
 * Round 18: not worked (time).
 * Round 19: not worked (time).
 */
#include "player.h"

struct HudState {
    u8 pad_00[0x6C];
    u32 x6C;
    u32 x70;
    u32 x74;
    u32 x78;
    u32 x7C;
    u32 x80;
    u16 x84;
    u16 x86;
    u16 x88;
    u16 x8A;
    u16 x8C;
    u16 x8E;
    u32 x90;
    u16 x94;
    u16 x96;
    u16 x98;
};

struct Row {
    u8 count;
    u8 pad_01[3];
    u32 *types;
    u8 pad_08[0xC];
};

struct Group {
    struct Row *rows;
    u32 pad_04;
};

extern struct HudState gUnk_03001D70;
extern struct OamData gUnk_03000EA0[];
extern volatile u16 gUnk_03001DF4;
extern u16 gUnk_03001DF6;
extern u8 gUnk_03001DF8;
extern u8 gUnk_03001E08;
extern u16 gUnk_03001E0A;
extern u16 gUnk_03001E0C;
extern s16 gUnk_03001724;
extern u8 gUnk_030012F4;
extern s8 gUnk_03000B58;
extern s8 gUnk_03000B74;
extern struct Group gUnk_08B2D578[];
extern u8 gUnk_0812D030[];
extern u8 gUnk_0812D028[];
extern u8 gUnk_0812CCA0[];
extern u8 gUnk_0812CC98[];
extern u8 gUnk_0812CD58[];
extern u8 gUnk_0812CD50[];
extern u8 gUnk_0812CE04[];
extern u8 gUnk_0812CDFC[];
extern u8 gUnk_0812CD0C[];
extern u8 gUnk_0812CD04[];

void sub_0806E024(u32 type, u16 x, u16 y, u16 *oamIndex, u16 *tileNum, u16 *vramOffset);

#define DMA3_SET(src, dst, ctrl)                            {                                                           volatile u32 *dma = (volatile u32 *)0x040000D4;         dma[0] = (u32)(src);                                    dma[1] = (u32)(dst);                                    dma[2] = (ctrl);                                        dma[2];                                             }

#define DMA_PAIR(vsrc, vctrl, osrc)                                          DMA3_SET(vsrc, 0x06010000 + *vramOffset, vctrl);                          DMA3_SET(osrc, &gUnk_03000EA0[*oamIndex], 0x84000002);

#define SPR(xe, ye)                                              gUnk_03000EA0[*oamIndex].tileNum += *tileNum;                gUnk_03000EA0[*oamIndex].x = (xe);                           gUnk_03000EA0[*oamIndex].y = (ye);

#define NEXT(v, t)               (*oamIndex)++;               *vramOffset += (v);          *tileNum += (t);

void sub_0806E594(u16 *oamIndex, u16 *tileNum, u16 *vramOffset)
{

    if (gUnk_03001DF4 != 0 && gUnk_03001D70.x90 != 0) {
        if (gUnk_03001D70.x94 & 0x10) {
            u16 i;
            u8 *s30 = gUnk_0812D030;
            asm("" : "+r"(s30));
            DMA_PAIR(s30, 0x84000040, gUnk_0812D028)
            SPR(gUnk_03001DF6 - (gUnk_03001DF4 >> 1) - 0x10, gUnk_03001DF8 + gUnk_03001E08)
            NEXT(0x100, 8)
            DMA_PAIR(s30, 0x84000040, gUnk_0812D028)
            SPR((gUnk_03001DF4 >> 1) + gUnk_03001DF6, gUnk_03001E08 + gUnk_03001DF8)
            gUnk_03000EA0[*oamIndex].hFlip = 1;
            NEXT(0x100, 8)
            for (i = 0; i < gUnk_03001DF4; i += 0x10) {
                DMA_PAIR(gUnk_0812CCA0, 0x84000010, gUnk_0812CC98)
                SPR(gUnk_03001DF6 - (gUnk_03001DF4 >> 1) + i, gUnk_03001E08 + gUnk_03001DF8)
                NEXT(0x40, 2)
                DMA_PAIR(gUnk_0812CCA0, 0x84000010, gUnk_0812CC98)
                SPR(gUnk_03001DF6 - (gUnk_03001DF4 >> 1) + i, gUnk_03001E08 + 0x18 + gUnk_03001DF8)
                gUnk_03000EA0[*oamIndex].vFlip = 1;
                NEXT(0x40, 2)
            }
            {
                u16 x = gUnk_03001D70.x86 - (gUnk_03001D70.x84 >> 1);
                u16 y = gUnk_03001D70.x88 + 8 + gUnk_03001D70.x98;
                u16 j;
                struct Row *row;
                for (j = 0; row = ({ struct Group *gr = gUnk_08B2D578; asm("" : "+r"(gr)); &gr[((gUnk_03000B74 + 1) >> 1) + gUnk_03000B58 * 7].rows[gUnk_03001D70.x8E]; }), j < row->count; j++) {
                    sub_0806E024(row->types[j], x, y, oamIndex, tileNum, vramOffset);
                    x += 0x10;
                }
            }
        } else if (gUnk_03001D70.x94 & 4) {
            DMA_PAIR(gUnk_0812CD58, 0x84000020, gUnk_0812CD50)
            SPR(gUnk_03001D70.x86 - 8, gUnk_03001D70.x88 + 0x10 + gUnk_03001D70.x98)
            NEXT(0x80, 4)
        } else if (gUnk_03001D70.x94 & 8) {
            DMA_PAIR(gUnk_0812CE04, 0x84000080, gUnk_0812CDFC)
            SPR(gUnk_03001D70.x86 - 0x10, gUnk_03001D70.x88 + gUnk_03001D70.x98)
            NEXT(0x200, 0x10)
        }
        if (gUnk_03001D70.x94 & 2) {
            DMA_PAIR(gUnk_0812CD0C, 0x84000008, gUnk_0812CD04)
            SPR(gUnk_03001D70.x8C - 4, gUnk_03001D70.x88 + 0x22 + gUnk_03001D70.x96)
            NEXT(0x20, 1)
        }
        if (gUnk_03001D70.x94 & 1) {
            DMA_PAIR(gUnk_0812CD0C, 0x84000008, gUnk_0812CD04)
            SPR(gUnk_03001D70.x8A - 4, gUnk_03001D70.x88 + 0x2C)
            NEXT(0x20, 1)
        }
    }
    if (gUnk_03001E0C != 0xFFFF) {
        volatile u32 *dma = (volatile u32 *)0x040000D4;
        dma[0] = gUnk_03001D70.x70;
        dma[1] = (u32)&gUnk_03000EA0[*oamIndex];
        dma[2] = 0x84000002;
        dma[2];
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001D70.x6C;
        gUnk_03000EA0[*oamIndex].x = gUnk_03001E0A - gUnk_03001724;
        gUnk_03000EA0[*oamIndex].y = gUnk_03001E0C - gUnk_030012F4;
        (*oamIndex)++;
        dma[0] = gUnk_03001D70.x78;
        dma[1] = (u32)&gUnk_03000EA0[*oamIndex];
        dma[2] = 0x84000002;
        dma[2];
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001D70.x74;
        gUnk_03000EA0[*oamIndex].x = gUnk_03001E0A - (gUnk_03001724 - 0x38);
        gUnk_03000EA0[*oamIndex].y = gUnk_03001E0C - gUnk_030012F4;
        (*oamIndex)++;
        dma[0] = gUnk_03001D70.x80;
        dma[1] = (u32)&gUnk_03000EA0[*oamIndex];
        dma[2] = 0x84000002;
        dma[2];
        gUnk_03000EA0[*oamIndex].tileNum = gUnk_03001D70.x7C;
        gUnk_03000EA0[*oamIndex].x = gUnk_03001E0A - (gUnk_03001724 - 0x28);
        gUnk_03000EA0[*oamIndex].y = gUnk_03001E0C - (gUnk_030012F4 - 0x10);
        (*oamIndex)++;
    }
}
