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

extern struct Sel *gUnk_030000E8;
extern struct Ent *gUnk_030000F8;
extern struct OamData gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl)                         {                                                        volatile u32 *dma = (volatile u32 *)0x040000D4;         dma[0] = (u32)(src);                                 dma[1] = (u32)(dst);                                 dma[2] = (ctrl);                                     dma[2];                                          }

void sub_08022340(u16 *idx, u16 *t1, u16 *vram, u32 *a, u32 *b)
{
    *a = 0x1E;
    *b = gUnk_030000E8->x00 + 0x32;
    if (gUnk_030000F8[gUnk_030000E8->x01].x00 == 1) {
        DMA3_SET(0x0811BCB8, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x0811BCB0, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    else if (gUnk_030000F8[gUnk_030000E8->x01].x00 == 2) {
        DMA3_SET(0x0811BD64, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x0811BD5C, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    else if (gUnk_030000F8[gUnk_030000E8->x01].x00 == 3) {
        DMA3_SET(0x0811BC0C, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x0811BC04, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    else if (gUnk_030000F8[gUnk_030000E8->x01].x00 == 4) {
        DMA3_SET(0x081257D8, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x081257D0, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    else if (gUnk_030000F8[gUnk_030000E8->x01].x00 == 5) {
        DMA3_SET(0x08125930, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x08125928, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    *a = 0x66;
    *b = gUnk_030000E8->x00 + 0x32;
    if (gUnk_030000F8[gUnk_030000E8->x02].x00 == 1) {
        DMA3_SET(0x0811BCB8, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x0811BCB0, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    else if (gUnk_030000F8[gUnk_030000E8->x02].x00 == 2) {
        DMA3_SET(0x0811BD64, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x0811BD5C, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    else if (gUnk_030000F8[gUnk_030000E8->x02].x00 == 3) {
        DMA3_SET(0x0811BC0C, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x0811BC04, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    else if (gUnk_030000F8[gUnk_030000E8->x02].x00 == 4) {
        DMA3_SET(0x081257D8, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x081257D0, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    else if (gUnk_030000F8[gUnk_030000E8->x02].x00 == 5) {
        DMA3_SET(0x08125930, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x08125928, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    *a = 0xAE;
    *b = gUnk_030000E8->x00 + 0x32;
    if (gUnk_030000F8[gUnk_030000E8->x03].x00 == 1) {
        DMA3_SET(0x0811BCB8, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x0811BCB0, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    else if (gUnk_030000F8[gUnk_030000E8->x03].x00 == 2) {
        DMA3_SET(0x0811BD64, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x0811BD5C, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    else if (gUnk_030000F8[gUnk_030000E8->x03].x00 == 3) {
        DMA3_SET(0x0811BC0C, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x0811BC04, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    else if (gUnk_030000F8[gUnk_030000E8->x03].x00 == 4) {
        DMA3_SET(0x081257D8, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x081257D0, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
    else if (gUnk_030000F8[gUnk_030000E8->x03].x00 == 5) {
        DMA3_SET(0x08125930, 0x06010000 + *vram, 0x84000020);
        DMA3_SET(0x08125928, &gUnk_03000EA0[*idx], 0x84000002);
        gUnk_03000EA0[*idx].x = *a;
        *(u8 *)&gUnk_03000EA0[*idx] = *b;
        gUnk_03000EA0[*idx].tileNum += *t1;
        gUnk_03000EA0[*idx].priority = 1;
        (*idx)++;
        *vram += 0x80;
        *t1 += 4;
        DMA3_SET(gUnk_03000EA0, 0x07000000, 0x80000200);
    }
}
