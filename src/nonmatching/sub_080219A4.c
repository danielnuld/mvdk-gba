/* NONMATCHING: stack layout (ROM has fill at sp+4, idx/t1/t2 at sp+8..) and idx/a/b address registers differ */
#include "player.h"

struct Ctx {
    u8 x00;
    u8 state;
    u8 pad02[6];
    u32 x08;
    u32 x0C;
    u8 pad10[4];
    u16 timer;
    u8 x16;
    u8 x17;
};

extern struct Ctx *gUnk_030000D4;
extern void (*gUnk_030000E0)(u16 *, u16 *, u16 *, u32 *, u32 *);
extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl)                         {                                                        volatile u32 *dma = (volatile u32 *)0x040000D4;         dma[0] = (u32)(src);                                 dma[1] = (u32)(dst);                                 dma[2] = (ctrl);                                     dma[2];                                          }

void sub_080219A4(void)
{
    u32 fill;
    u32 a, b;
    u16 idx, t1, t2;

    idx = 0;
    t1 = gUnk_03001930;
    t2 = gUnk_0300192C;
    fill = 0xA0;
    DMA3_SET(&fill, gUnk_03000EA0, 0x85000100);
    a = 8;
    b = 0;
    DMA3_SET(0x082EBE58, &gUnk_03000EA0[idx], 0x84000002);
    gUnk_03000EA0[idx].x = a;
    *(u8 *)&gUnk_03000EA0[idx] = b;
    gUnk_03000EA0[idx].tileNum = gUnk_030000D4->x08;
    idx++;
    a = 0x20;
    b = 4;
    if (gUnk_030000D4->x17 != 0) {
        DMA3_SET(0x082ECB38, &gUnk_03000EA0[idx], 0x84000002);
        gUnk_03000EA0[idx].x = a;
        *(u8 *)&gUnk_03000EA0[idx] = b;
        gUnk_03000EA0[idx].paletteNum = 0xA;
        gUnk_03000EA0[idx].tileNum = gUnk_030000D4->x0C + gUnk_030000D4->x17 * 2;
        idx++;
        a += 8;
    }
    DMA3_SET(0x082ECB38, &gUnk_03000EA0[idx], 0x84000002);
    gUnk_03000EA0[idx].x = a;
    *(u8 *)&gUnk_03000EA0[idx] = b;
    gUnk_03000EA0[idx].paletteNum = 0xA;
    gUnk_03000EA0[idx].tileNum = gUnk_030000D4->x0C + gUnk_030000D4->x16 * 2;
    idx++;
    gUnk_030000E0(&idx, &t1, &t2, &a, &b);
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
}
