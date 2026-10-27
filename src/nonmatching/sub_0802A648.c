/* NONMATCHING: registers only: d2 lands in ip/r3 and the masked tile in r7, ROM has d2 in r7 and the tile in ip (via r3 mask).
 * -dg: tile (save & 0x3FF, 9 refs / live 63) outranks d2 (14 refs / live 132) so d2 gets ip. Tried: d2 at function or
 * outer-loop scope, reusing dma, a DMA3 macro (worse), a tile local, tileNum = save.
 * Round 7: do { } while (0) around d2[0] = ... fixes d2/tile (ip) but swaps i/j and the 082E4C44 temp (38 lines); every 1- and 2-statement do-while combination on top: none below 22.
 * Round 8: dma[1] = (u32)gUnk_06010000 + *p2 (the pool word is that symbol): still 22. */
#include "player.h"

extern u8 gUnk_03000131;
extern u8 gUnk_03000132;
extern u8 gUnk_06010000[];
extern struct OamData gUnk_03000EA0[];
extern u8 gUnk_082E4C44[];
extern u8 gUnk_082E4C4C[];

void sub_0802A648(u16 *idx, u16 *p1, u16 *p2)
{
    volatile u32 *dma;
    u32 save;
    u32 sx;
    u32 sy;
    u16 i;
    u16 j;

    dma = (volatile u32 *)0x040000D4;
    dma[0] = (u32)gUnk_082E4C4C;
    dma[1] = 0x06010000 + *p2;
    dma[2] = 0x84000080;
    dma[2];
    save = *p1;
    *p1 = save + 0x10;
    *p2 += 0x200;
    sx = (u32)((0xF0 - (gUnk_03000131 << 5)) << 15) >> 16;
    sy = (u32)((0xA0 - (gUnk_03000132 << 5)) << 15) >> 16;
    for (i = 0; i < gUnk_03000132; i++) {
        for (j = 0; j < gUnk_03000131; j++) {
            volatile u32 *d2 = (volatile u32 *)0x040000D4;
            d2[0] = (u32)gUnk_082E4C44;
            d2[1] = (u32)&gUnk_03000EA0[*idx];
            d2[2] = 0x84000002;
            d2[2];
            gUnk_03000EA0[*idx].tileNum = save & 0x3FF;
            gUnk_03000EA0[*idx].x = (j << 5) + sx;
            gUnk_03000EA0[*idx].y = (i << 5) + sy;
            gUnk_03000EA0[*idx].paletteNum = 0;
            gUnk_03000EA0[*idx].priority = 1;
            (*idx)++;
        }
    }
}
