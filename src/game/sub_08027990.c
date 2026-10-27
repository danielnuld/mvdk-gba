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
    u32 y;
    u32 x;
    u16 b;
    u16 a;
    u16 count;
    volatile u32 fill;

    count = 0;
    a = gUnk_03001930;
    b = gUnk_0300192C;
    fill = 0xA0;
    DMA3_SET(&fill, gUnk_03000EA0, 0x85000100);
    x = 8;
    y = 0;
    DMA3_SET(gUnk_082EBE58, &gUnk_03000EA0[count], 0x84000002);
    gUnk_03000EA0[count].x = x;
    *(u8 *)&gUnk_03000EA0[count] = y;
    gUnk_03000EA0[count].tileNum = gUnk_030000F4->x1C;
    count++;
    x = 0x20;
    y = 4;
    if (gUnk_030000F4->x2B != 0) {
        DMA3_SET(gUnk_082ECB38, &gUnk_03000EA0[count], 0x84000002);
        gUnk_03000EA0[count].x = x;
        *(u8 *)&gUnk_03000EA0[count] = y;
        gUnk_03000EA0[count].paletteNum = 10;
        gUnk_03000EA0[count].tileNum = gUnk_030000F4->x2B * 2 + gUnk_030000F4->x20;
        count++;
        x += 8;
    }
    DMA3_SET(gUnk_082ECB38, &gUnk_03000EA0[count], 0x84000002);
    gUnk_03000EA0[count].x = x;
    *(u8 *)&gUnk_03000EA0[count] = y;
    gUnk_03000EA0[count].paletteNum = 10;
    gUnk_03000EA0[count].tileNum = gUnk_030000F4->x2A * 2 + gUnk_030000F4->x20;
    count++;
    gUnk_03000C08(&count, &a, &b, &x, &y);
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
}
