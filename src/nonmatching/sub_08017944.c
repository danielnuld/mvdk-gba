/* NONMATCHING: registers only (ROM loads the table sym, adds #0x10, then indexes; ours folds sym+0x10) Tried Frame[]/Item[] arrays, (u8 *)sym + 0x10 casts, a local table pointer, (T *)(i * 24 + base): all fold sym+0x10 into one pool word. */
#include "player.h"

struct OamCtx {
    u8 pad0[2];
    u16 index;
    u8 pad4[0xA];
    u16 tile0E;
};

struct Frame {
    u8 pad0[0x10];
    u32 src;
    u8 pad14[4];
};

extern s8 gUnk_03000081;
struct Item { u32 src; u8 pad[20]; };
extern struct { u8 pad[0x10]; struct Item it[2]; } gUnk_08078CF4;
extern struct OamCtx *gUnk_03000094;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl)                         {                                                        volatile u32 *dma = (volatile u32 *)0x040000D4;         dma[0] = (u32)(src);                                 dma[1] = (u32)(dst);                                 dma[2] = (ctrl);                                     dma[2];                                          }

void sub_08017944(void)
{
    u32 i = 0;

    if (gUnk_03000081 == 1)
        i = 1;
    DMA3_SET((&gUnk_08078CF4.it[0])[i].src, &gUnk_03000EA0[gUnk_03000094->index], 0x84000002);
    gUnk_03000EA0[gUnk_03000094->index].tileNum += gUnk_03000094->tile0E;
    gUnk_03000EA0[gUnk_03000094->index].x = 0;
    *(u8 *)&gUnk_03000EA0[gUnk_03000094->index] = 0xFC;
    gUnk_03000EA0[gUnk_03000094->index].priority = 0;
    gUnk_03000094->index++;
}
