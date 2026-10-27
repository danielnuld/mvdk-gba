/* NONMATCHING: registers only: the pointer reload of *xOut before the 0x1FF mask is "mov r3, r8" (ROM: "mov r0, r8") in all six blocks
 * Round 7: the reload register for *xOut follows reload round-robin (0x1FF is a spilled HImode pseudo, reloaded in r3). Tried: s32 *xOut/*yOut, casts and & 0x1FF on the stored value (worse), a u32 temp, an OamData pointer local. */
#include "player.h"

struct A {
    u8 x00, x01, x02, x03, x04, x05, x06, x07, x08;
};

struct B {
    u8 pad[0x18];
    u8 x18, x19;
};

struct E {
    u8 x00, x01, x02, x03, x04, x05, x06, x07;
};

struct T {
    u8 x00;
    u8 pad[0x23];
};

extern struct A *gUnk_030000E8;
extern struct B *gUnk_030000F4;
extern struct E *gUnk_030000F8;
extern struct OamData gUnk_03000EA0[];
extern struct T gUnk_082B34B4[];
extern struct T gUnk_082B55E4[];

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

#define BLOCK(f, XV, YV, TAB, TI, SRC, OAMSRC)                                           \
    if (gUnk_030000F8[gUnk_030000E8->f].x05 != 0) {                                      \
        *xOut = XV;                                                                      \
        *yOut = YV;                                                                      \
        DMA3_SET((TAB[gUnk_030000E8->TI].x00 << 10) + SRC, 0x06010000 + *vram, 0x84000100); \
        DMA3_SET(OAMSRC, &gUnk_03000EA0[*idx], 0x84000002);                              \
        gUnk_03000EA0[*idx].x = *xOut;                                                   \
        *(u8 *)&gUnk_03000EA0[*idx] = *yOut;                                             \
        gUnk_03000EA0[*idx].tileNum += *tile;                                            \
        gUnk_03000EA0[*idx].priority = 1;                                                \
        gUnk_03000EA0[*idx].paletteNum = gUnk_030000F8[gUnk_030000E8->f].x06;            \
        (*idx)++;                                                                        \
        *vram += 0x400;                                                                  \
        *tile += 0x20;                                                                   \
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);                                 \
    }

#define G1(f) BLOCK(f, gUnk_030000F8[gUnk_030000E8->f].x01 + 0xF, gUnk_030000F4->x19 - 0x10, gUnk_082B34B4, x04, 0x082B354C, 0x082B3544)
#define G2(f) BLOCK(f, gUnk_030000F8[gUnk_030000E8->f].x02, gUnk_030000F4->x18 - 0xA, gUnk_082B55E4, x05, 0x082B567C, 0x082B5674)

void sub_080251A0(u16 *idx, u16 *tile, u16 *vram, u32 *xOut, u32 *yOut)
{
    if (gUnk_030000E8->x08 != 0) {
        G1(x01)
        G1(x02)
        G1(x03)
    }
    if (gUnk_030000E8->x07 != 0) {
        G2(x01)
        G2(x02)
        G2(x03)
    }
}
