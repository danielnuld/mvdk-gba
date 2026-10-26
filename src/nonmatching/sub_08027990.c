/* NONMATCHING: stack layout (ROM: fill@4 count@8 a@0xa b@0xc, frame 0x20, &a/&b spilled); logic and DMA/OAM sequence match */
#include "player.h"

struct Sel {
    u8 pad0[0x1C];
    u32 x1C;
    u32 x20;
    u8 pad24[6];
    u8 x2A;
    u8 x2B;
};

extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern struct Sel *gUnk_030000F4;
extern struct OamData gUnk_03000EA0[];
extern void (*gUnk_03000C08)(u16 *, u16 *, u16 *, u32 *, u32 *);
extern u8 gUnk_082EBE58[];
extern u8 gUnk_082ECB38[];

#define DMA3_SET(src, dst, ctrl)                                \
    {                                                           \
        volatile u32 *dma = (volatile u32 *)0x040000D4;         \
        dma[0] = (u32)(src);                                    \
        dma[1] = (u32)(dst);                                    \
        dma[2] = (ctrl);                                        \
        dma[2];                                                 \
    }

void sub_08027990(void)
{
    u32 fill;
    u16 count;
    u16 ab[2];
    u32 x;
    u32 y;
    u16 *pc = &count;
    u16 *pa;
    u16 *pb;

    *pc = 0;
    pa = &ab[0];
    *pa = gUnk_03001930;
    pb = &ab[1];
    *pb = gUnk_0300192C;
    fill = 0xA0;
    DMA3_SET(&fill, gUnk_03000EA0, 0x85000100);
    x = 8;
    y = 0;
    DMA3_SET(gUnk_082EBE58, &gUnk_03000EA0[*pc], 0x84000002);
    gUnk_03000EA0[*pc].x = x;
    *(u8 *)&gUnk_03000EA0[*pc] = y;
    gUnk_03000EA0[*pc].tileNum = gUnk_030000F4->x1C;
    (*pc)++;
    x = 0x20;
    y = 4;
    if (gUnk_030000F4->x2B != 0) {
        DMA3_SET(gUnk_082ECB38, &gUnk_03000EA0[*pc], 0x84000002);
        gUnk_03000EA0[*pc].x = x;
        *(u8 *)&gUnk_03000EA0[*pc] = y;
        gUnk_03000EA0[*pc].paletteNum = 10;
        gUnk_03000EA0[*pc].tileNum = gUnk_030000F4->x20 + gUnk_030000F4->x2B * 2;
        (*pc)++;
        x += 8;
    }
    DMA3_SET(gUnk_082ECB38, &gUnk_03000EA0[*pc], 0x84000002);
    gUnk_03000EA0[*pc].x = x;
    *(u8 *)&gUnk_03000EA0[*pc] = y;
    gUnk_03000EA0[*pc].paletteNum = 10;
    gUnk_03000EA0[*pc].tileNum = gUnk_030000F4->x20 + gUnk_030000F4->x2A * 2;
    (*pc)++;
    gUnk_03000C08(pc, pa, pb, &x, &y);
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
}
