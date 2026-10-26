#include "player.h"

struct Sel {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
};

struct Ent {
    u8 x00;
    u8 x01;
    u8 pad02[3];
    u8 x05;
    u8 x06;
    u8 x07;
};

struct Misc {
    u8 pad00[0x19];
    u8 x19;
};

extern struct Sel *gUnk_030000E8;
extern struct Misc *gUnk_030000F4;
extern struct Ent *gUnk_030000F8;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl)                         {                                                        volatile u32 *dma = (volatile u32 *)0x040000D4;         dma[0] = (u32)(src);                                 dma[1] = (u32)(dst);                                 dma[2] = (ctrl);                                     dma[2];                                          }

void sub_0802200C(u16 *idx, u16 *t1, u16 *vram, u32 *a, u32 *b)
{
    if (gUnk_030000F8[gUnk_030000E8->x01].x05 != 0) {
        *a = gUnk_030000F8[gUnk_030000E8->x01].x01;
        *b = gUnk_030000F4->x19;
        DMA3_SET(0x082AEF7C, 0x06010000 + *vram, 0x84000200);
        DMA3_SET(0x082AEF74, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        gUnk_03000EA0[*idx].paletteNum = gUnk_030000F8[gUnk_030000E8->x01].x06;
        (*idx)++;
        *vram += 0x800;
        *t1 += 0x40;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    if (gUnk_030000F8[gUnk_030000E8->x02].x05 != 0) {
        *a = gUnk_030000F8[gUnk_030000E8->x02].x01;
        *b = gUnk_030000F4->x19;
        DMA3_SET(0x082AEF7C, 0x06010000 + *vram, 0x84000200);
        DMA3_SET(0x082AEF74, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        gUnk_03000EA0[*idx].paletteNum = gUnk_030000F8[gUnk_030000E8->x02].x06;
        (*idx)++;
        *vram += 0x800;
        *t1 += 0x40;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    if (gUnk_030000F8[gUnk_030000E8->x03].x05 != 0) {
        *a = gUnk_030000F8[gUnk_030000E8->x03].x01;
        *b = gUnk_030000F4->x19;
        DMA3_SET(0x082AEF7C, 0x06010000 + *vram, 0x84000200);
        DMA3_SET(0x082AEF74, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        gUnk_03000EA0[*idx].paletteNum = gUnk_030000F8[gUnk_030000E8->x03].x06;
        (*idx)++;
        *vram += 0x800;
        *t1 += 0x40;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
}
