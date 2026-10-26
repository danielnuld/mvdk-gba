#include "global.h"

struct Tile {
    u8 pad0[0xC];
    s32 x0C[2];
    u8 pad14[0x1C];
    u16 x30;
    u16 x32;
    u16 x34;
    u8 pad36[0xA];
    u32 x40[3];
};

struct Sel {
    u8 x00, x01, x02, x03, x04, x05, x06, x07;
    u8 x08, x09, x0A, x0B, x0C;
};

struct Ctx {
    u8 x00, x01, x02, x03;
};

struct Misc {
    u16 x00;
    u16 x02;
    u8 x04, x05, x06, x07, x08, x09, x0A, x0B, x0C;
    u8 x0D, x0E, x0F, x10, x11, x12, x13, x14, x15;
    u8 x16, x17, x18, x19;
    u8 pad1A[2];
    u32 x1C;
    u32 x20;
    u8 pad24[4];
    u16 x28;
};

struct Ent {
    u8 x00, x01, x02, x03, x04, x05, x06, x07;
};

extern struct Tile gUnk_0886022C;
extern u8 gUnk_088637E8[];
extern void *gUnk_030000E4;
extern struct Sel *gUnk_030000E8;
extern struct Ctx *gUnk_030000EC;
extern struct Ctx *gUnk_030000F0;
extern struct Misc *gUnk_030000F4;
extern struct Ent *gUnk_030000F8;
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern s32 gUnk_030009DC;
extern s32 gUnk_03000B54;
extern u32 gUnk_03000C10, gUnk_03000C08;
extern u16 gUnk_03000C04, gUnk_03000C0C;
extern u32 gUnk_080798E8[], gUnk_08079938[];

#define DMA3_SET(src, dst, ctrl) { volatile u32 *dma = (volatile u32 *)0x040000D4; dma[0] = (u32)(src); dma[1] = (u32)(dst); dma[2] = (ctrl); dma[2]; }

void sub_08034898(u32);
void sub_080720AC(void);
void sub_0807204C(u32 a, u32 b, u32 c);
void *sub_08034854(u32 size);
s32 sub_0802F5C0(s32 n);
s32 sub_0804A244(void);
u16 sub_08032F24(void *tab, u32 n);
void *sub_08006968(void *p);
void sub_08029CDC(u16, u16, u16);
void CpuSet(const void *src, void *dst, u32 control);
u32 sub_0800F0C4(u32 src, u16 *tileNum, u16 *vramOffset, u16 size);
void sub_08032788(u32 a, u32 b);

void sub_08027068(void)
{
    void *tab[4];
    u8 s[2];
    volatile u16 fill;
    s32 a, b, ma, mb;
    u8 i;
    struct Tile *t;

    sub_08034898(0);
    sub_080720AC();
    sub_0807204C(0x44, 0x80, 0);
    gUnk_030000E8 = sub_08034854(0x10);
    gUnk_030000EC = sub_08034854(4);
    gUnk_030000F0 = sub_08034854(4);
    gUnk_030000F4 = sub_08034854(0x2C);
    gUnk_030000F8 = sub_08034854(0x18);
    gUnk_030000F4->x28 = 0;
    gUnk_030012A0 = 0;
    gUnk_03001710 = 0;
    gUnk_03001930 = 0;
    gUnk_0300192C = 0;
    a = gUnk_030009DC;
    b = sub_0802F5C0(gUnk_03000B54);
    ma = a % 10;
    mb = b % 10;
    if ((b & 1) && (a & 1)) {
        if (mb == 7 || ma == 7)
            gUnk_030000E8->x0C = 5;
        else
            gUnk_030000E8->x0C = 4;
    } else {
        gUnk_030000E8->x0C = 2;
    }
    s[0] = 3;
    s[1] = 3;
    if (ma == 0) {
        if (mb == 1) { s[0] = 0; s[1] = 0; }
        else if (mb == 3) { s[0] = 2; s[1] = 2; }
        else if (mb == 5) { s[0] = 1; s[1] = 0; }
        else if (mb == 7) { s[0] = 3; s[1] = 2; }
        else if (mb == 9) { s[0] = 2; s[1] = 0; }
    } else if (ma == 1) {
        if (mb == 1) { s[0] = 0; s[1] = 1; }
        else if (mb == 3) { s[0] = 2; s[1] = 3; }
        else if (mb == 5) { s[0] = 1; s[1] = 1; }
        else if (mb == 7) { s[0] = 3; s[1] = 3; }
        else if (mb == 9) { s[0] = 2; s[1] = 1; }
    } else if (ma == 2) {
        if (mb == 1) { s[0] = 0; s[1] = 2; }
        else if (mb == 3) { s[0] = 3; s[1] = 0; }
        else if (mb == 5) { s[0] = 1; s[1] = 2; }
        else if (mb == 7) { s[0] = 0; s[1] = 0; }
        else if (mb == 9) { s[0] = 2; s[1] = 2; }
    } else if (ma == 3) {
        if (mb == 1) { s[0] = 0; s[1] = 3; }
        else if (mb == 3) { s[0] = 3; s[1] = 1; }
        else if (mb == 5) { s[0] = 1; s[1] = 3; }
        else if (mb == 7) { s[0] = 0; s[1] = 1; }
        else if (mb == 9) { s[0] = 2; s[1] = 3; }
    } else if (ma == 4) {
        if (mb == 1) { s[0] = 1; s[1] = 0; }
        else if (mb == 3) { s[0] = 3; s[1] = 2; }
        else if (mb == 5) { s[0] = 2; s[1] = 0; }
        else if (mb == 7) { s[0] = 0; s[1] = 2; }
        else if (mb == 9) { s[0] = 3; s[1] = 0; }
    } else if (ma == 5) {
        if (mb == 1) { s[0] = 1; s[1] = 1; }
        else if (mb == 3) { s[0] = 3; s[1] = 3; }
        else if (mb == 5) { s[0] = 2; s[1] = 1; }
        else if (mb == 7) { s[0] = 0; s[1] = 3; }
        else if (mb == 9) { s[0] = 3; s[1] = 1; }
    } else if (ma == 6) {
        if (mb == 1) { s[0] = 1; s[1] = 2; }
        else if (mb == 3) { s[0] = 0; s[1] = 0; }
        else if (mb == 5) { s[0] = 2; s[1] = 2; }
        else if (mb == 7) { s[0] = 1; s[1] = 0; }
        else if (mb == 9) { s[0] = 3; s[1] = 2; }
    } else if (ma == 7) {
        if (mb == 1) { s[0] = 1; s[1] = 3; }
        else if (mb == 3) { s[0] = 0; s[1] = 1; }
        else if (mb == 5) { s[0] = 2; s[1] = 3; }
        else if (mb == 7) { s[0] = 1; s[1] = 1; }
        else if (mb == 9) { s[0] = 3; s[1] = 3; }
    } else if (ma == 8) {
        if (mb == 1) { s[0] = 2; s[1] = 0; }
        else if (mb == 3) { s[0] = 0; s[1] = 2; }
        else if (mb == 5) { s[0] = 3; s[1] = 0; }
        else if (mb == 7) { s[0] = 1; s[1] = 2; }
        else if (mb == 9) { s[0] = 1; s[1] = 3; }
    } else if (ma == 9) {
        if (mb == 1) { s[0] = 2; s[1] = 1; }
        else if (mb == 3) { s[0] = 0; s[1] = 3; }
        else if (mb == 5) { s[0] = 3; s[1] = 1; }
        else if (mb == 7) { s[0] = 1; s[1] = 3; }
        else if (mb == 9) { s[0] = 2; s[1] = 0; }
    }
    switch (s[0]) {
    case 0:
        gUnk_030000F4->x00 = 0xB8;
        gUnk_030000F4->x04 = 0;
        gUnk_030000F4->x05 = 5;
        gUnk_030000F4->x06 = 1;
        break;
    case 1:
        gUnk_030000F4->x00 = 0x140;
        gUnk_030000F4->x04 = 4;
        gUnk_030000F4->x05 = 3;
        gUnk_030000F4->x06 = 2;
        gUnk_030000F4->x07 = 2;
        gUnk_030000F4->x08 = 1;
        gUnk_030000F4->x09 = 2;
        gUnk_030000F4->x0A = 2;
        gUnk_030000F4->x0B = 2;
        gUnk_030000F4->x0C = 2;
        break;
    case 2:
        gUnk_030000F4->x00 = 0x19A;
        gUnk_030000F4->x04 = 1;
        gUnk_030000F4->x05 = 5;
        gUnk_030000F4->x06 = 2;
        gUnk_030000F4->x07 = 3;
        gUnk_030000F4->x08 = 1;
        gUnk_030000F4->x09 = 0;
        gUnk_030000F4->x0A = 2;
        gUnk_030000F4->x0B = 2;
        gUnk_030000F4->x0C = 2;
        break;
    case 3:
        gUnk_030000F4->x00 = 0xE8;
        gUnk_030000F4->x04 = 2;
        gUnk_030000F4->x05 = 3;
        gUnk_030000F4->x06 = 4;
        gUnk_030000F4->x07 = 2;
        gUnk_030000F4->x08 = 2;
        gUnk_030000F4->x09 = 2;
        gUnk_030000F4->x0A = 2;
        gUnk_030000F4->x0B = 2;
        gUnk_030000F4->x0C = 2;
        break;
    }
    switch (s[1]) {
    case 0:
        gUnk_030000F4->x02 = 0x8A;
        gUnk_030000F4->x0D = 3;
        gUnk_030000F4->x0E = 2;
        gUnk_030000F4->x0F = 3;
        gUnk_030000F4->x10 = 3;
        gUnk_030000F4->x11 = 2;
        gUnk_030000F4->x12 = 0;
        gUnk_030000F4->x13 = 0;
        gUnk_030000F4->x14 = 0;
        gUnk_030000F4->x15 = 0;
        break;
    case 1:
        gUnk_030000F4->x02 = 0x50;
        gUnk_030000F4->x0D = 0;
        gUnk_030000F4->x0E = 2;
        gUnk_030000F4->x0F = 2;
        gUnk_030000F4->x10 = 0;
        gUnk_030000F4->x11 = 0;
        gUnk_030000F4->x12 = 0;
        gUnk_030000F4->x13 = 0;
        gUnk_030000F4->x14 = 0;
        gUnk_030000F4->x15 = 0;
        break;
    case 2:
        gUnk_030000F4->x02 = 0x78;
        gUnk_030000F4->x0D = 2;
        gUnk_030000F4->x0E = 5;
        gUnk_030000F4->x0F = 0;
        gUnk_030000F4->x10 = 5;
        gUnk_030000F4->x11 = 2;
        gUnk_030000F4->x12 = 2;
        gUnk_030000F4->x13 = 2;
        gUnk_030000F4->x14 = 2;
        gUnk_030000F4->x15 = 2;
        break;
    case 3:
        gUnk_030000F4->x02 = 0xAC;
        gUnk_030000F4->x0D = 0;
        gUnk_030000F4->x0E = 5;
        gUnk_030000F4->x0F = 2;
        gUnk_030000F4->x10 = 0;
        gUnk_030000F4->x11 = 3;
        gUnk_030000F4->x12 = 5;
        gUnk_030000F4->x13 = 0;
        gUnk_030000F4->x14 = 0;
        gUnk_030000F4->x15 = 0;
        break;
    }
    gUnk_030000F4->x16 = 0;
    gUnk_030000E8->x01 = 0;
    gUnk_030000E8->x02 = 1;
    gUnk_030000E8->x03 = 2;
    switch (sub_0804A244() % 6) {
    case 0:
        gUnk_030000F8[gUnk_030000E8->x01].x00 = 1;
        gUnk_030000F8[gUnk_030000E8->x02].x00 = gUnk_030000E8->x0C;
        gUnk_030000F8[gUnk_030000E8->x03].x00 = 3;
        break;
    case 1:
        gUnk_030000F8[gUnk_030000E8->x01].x00 = 3;
        gUnk_030000F8[gUnk_030000E8->x02].x00 = 1;
        gUnk_030000F8[gUnk_030000E8->x03].x00 = gUnk_030000E8->x0C;
        break;
    case 2:
        gUnk_030000F8[gUnk_030000E8->x01].x00 = gUnk_030000E8->x0C;
        gUnk_030000F8[gUnk_030000E8->x02].x00 = 3;
        gUnk_030000F8[gUnk_030000E8->x03].x00 = 1;
        break;
    case 3:
        gUnk_030000F8[gUnk_030000E8->x01].x00 = 1;
        gUnk_030000F8[gUnk_030000E8->x02].x00 = 3;
        gUnk_030000F8[gUnk_030000E8->x03].x00 = gUnk_030000E8->x0C;
        break;
    case 4:
        gUnk_030000F8[gUnk_030000E8->x01].x00 = 3;
        gUnk_030000F8[gUnk_030000E8->x02].x00 = gUnk_030000E8->x0C;
        gUnk_030000F8[gUnk_030000E8->x03].x00 = 1;
        break;
    case 5:
    default:
        gUnk_030000F8[gUnk_030000E8->x01].x00 = gUnk_030000E8->x0C;
        gUnk_030000F8[gUnk_030000E8->x02].x00 = 1;
        gUnk_030000F8[gUnk_030000E8->x03].x00 = 3;
        break;
    }
    tab[0] = gUnk_088637E8;
    tab[1] = &gUnk_0886022C;
    tab[2] = &gUnk_0886022C;
    tab[3] = gUnk_088637E8;
    *(volatile u16 *)0x04000000 = sub_08032F24(tab, 2);
    gUnk_030000E4 = sub_08006968(&gUnk_0886022C);
    fill = 0xA0;
    DMA3_SET(&fill, 0x07000000, 0x81000100);
    sub_08029CDC(gUnk_0886022C.x30, gUnk_0886022C.x32, gUnk_0886022C.x34);
    t = &gUnk_0886022C;
    for (i = 0; i < 2; i++) {
        if (t->x0C[i] > 0) {
            fill = 0;
            CpuSet(&fill, (void *)t->x40[i], ((t->x40[i + 1] - t->x40[i]) << 10 >> 11) | 0x01000000);
        }
    }
    gUnk_030000F4->x1C = gUnk_03001930;
    gUnk_030000F4->x20 = sub_0800F0C4(0x082EBE60, &gUnk_03001930, &gUnk_0300192C, 0x200);
    sub_0800F0C4(0x082ECB40, &gUnk_03001930, &gUnk_0300192C, 0x280);
    gUnk_030000F4->x17 = 0;
    gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
    gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
    gUnk_030000E8->x00 = 4;
    gUnk_030000F4->x18 = 0x14;
    gUnk_030000F4->x19 = 0x54;
    gUnk_030000EC->x00 = 0;
    gUnk_030000EC->x01 = 0;
    gUnk_030000EC->x02 = 2;
    gUnk_030000EC->x03 = 5;
    gUnk_03000C04 = 0;
    gUnk_03000C0C = 0x80;
    gUnk_030000F0->x01 = 0;
    gUnk_030000F8[gUnk_030000E8->x01].x01 = 0x10;
    gUnk_030000F8[gUnk_030000E8->x01].x02 = 0x10;
    gUnk_030000F8[gUnk_030000E8->x01].x03 = 0x10;
    gUnk_030000F8[gUnk_030000E8->x01].x04 = 0x45;
    gUnk_030000F8[gUnk_030000E8->x01].x05 = 1;
    gUnk_030000F8[gUnk_030000E8->x01].x06 = 8;
    gUnk_030000F8[gUnk_030000E8->x02].x01 = 0x58;
    gUnk_030000F8[gUnk_030000E8->x02].x02 = 0x58;
    gUnk_030000F8[gUnk_030000E8->x02].x03 = 0x58;
    gUnk_030000F8[gUnk_030000E8->x02].x04 = 0x45;
    gUnk_030000F8[gUnk_030000E8->x02].x05 = 1;
    gUnk_030000F8[gUnk_030000E8->x02].x06 = 6;
    gUnk_030000F8[gUnk_030000E8->x03].x01 = 0xA0;
    gUnk_030000F8[gUnk_030000E8->x03].x02 = 0xA0;
    gUnk_030000F8[gUnk_030000E8->x03].x03 = 0xA0;
    gUnk_030000F8[gUnk_030000E8->x03].x04 = 0x45;
    gUnk_030000F8[gUnk_030000E8->x03].x05 = 1;
    gUnk_030000F8[gUnk_030000E8->x03].x06 = 7;
    gUnk_030000E8->x09 = 0;
    gUnk_030000E8->x0B = 5;
    gUnk_030000E8->x0A = 0;
    gUnk_030000E8->x04 = 0;
    gUnk_030000E8->x05 = 0;
    gUnk_030000E8->x06 = 1;
    gUnk_030000E8->x07 = 0;
    gUnk_030000E8->x08 = 1;
    gUnk_030000F0->x02 = 3;
    sub_08032788(10, 3);
}
