/* NONMATCHING: one register: the tileNum ldrh goes to r4 instead of r0 (2 insns differ). It is a reload of the unallocated *tileNum pseudo (REG_EQUIV mem); reload's round-robin picks spill reg r4 (spill order r1, r0, r4). Tried: setter types, inline helpers for x/y/tileNum, DMA operand orders, += vs = a + b: no change */
#include "player.h"

extern u8 gUnk_03000A10[];
extern struct OamData gUnk_03000EA0[];

void sub_0800A2B8(u32 a, u32 b, u16 *oamIndex, u16 *tileNum, u16 *vramOffset);

#define DMA3_SET(src, dst, ctrl) { \
    volatile u32 *dma = (volatile u32 *)0x040000D4; \
    dma[0] = (u32)(src); \
    dma[1] = (u32)(dst); \
    dma[2] = (ctrl); \
    dma[2]; \
}

/* inline setters: the ROM loads 0xFFFC from the pool and strb's it (a literal assignment folds to 0xFC) */
static inline void sety(struct OamData *o, u16 y) { o->y = y; }
static inline void setx(struct OamData *o, u16 x) { o->x = x; }

void sub_0800CE44(u16 *oamIndex, u16 *tileNum, u16 *vramOffset)
{
    if (gUnk_03000A10[0x7B] != 0 && gUnk_03000A10[0xD6] != 0) {
        DMA3_SET(0x085882C0 + (gUnk_03000A10[0x7C] << 10), 0x06010000 + *vramOffset, 0x84000100);
        DMA3_SET(0x085882B8, &gUnk_03000EA0[*oamIndex], 0x84000002);
        setx(&gUnk_03000EA0[*oamIndex], 0x14);
        sety(&gUnk_03000EA0[*oamIndex], 0xFFFC);
        gUnk_03000EA0[*oamIndex].tileNum += *tileNum;
        (*oamIndex)++;
        *vramOffset += 0x400;
        *tileNum += 0x20;
    }
    if (gUnk_03000A10[0x30] != 0 || gUnk_03000A10[0xD6] != 0) {
        sub_0800A2B8(8, 0, oamIndex, tileNum, vramOffset);
    }
}
