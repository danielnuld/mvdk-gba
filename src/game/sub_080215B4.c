#include "menu0802.h"

struct Tile {
    u8 pad0[0x30];
    u16 x30;
    u16 x32;
    u16 x34;
    u8 pad36[0xA];
    u32 x40;
    u32 x44;
};

extern struct Tile gUnk_0885C4C4;
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u16 gUnk_03001930;
extern u16 gUnk_0300192C;
extern s32 gUnk_030009DC;
extern s32 gUnk_03000B54;

#define DMA3_SET(src, dst, ctrl)                         {                                                        volatile u32 *dma = (volatile u32 *)0x040000D4;         dma[0] = (u32)(src);                                 dma[1] = (u32)(dst);                                 dma[2] = (ctrl);                                     dma[2];                                          }

void sub_08034898(u32);
void sub_080720AC(void);
void sub_0807204C(u32 a, u32 b, u32 c);
void *sub_08034854(u32 size);
s32 sub_0802F5C0(s32 n);
s32 sub_0804A244(void);
void sub_08032F24(void *tab, u32 n);
struct MenuC *sub_08006968(void *p);
void sub_08029CDC(u16, u16, u16);
void CpuSet(const void *src, void *dst, u32 control);
u32 sub_0800F0C4(u32 src, u16 *tileNum, u16 *vramOffset, u16 size);
void sub_08032788(u32 a, u32 b);

void sub_080215B4(void)
{
    void *tab[4];
    volatile u16 fill;
    s32 a, b, ma, mb;

    sub_08034898(0);
    sub_080720AC();
    sub_0807204C(0x44, 0x80, 0);
    gUnk_030000D0 = sub_08034854(0xc);
    gUnk_030000D4 = sub_08034854(0x18);
    gUnk_030000D8 = sub_08034854(0x18);
    gUnk_030000D4->x14 = 0;
    gUnk_030012A0 = 0;
    gUnk_03001710 = 0;
    gUnk_03001930 = 0;
    gUnk_0300192C = 0;
    a = gUnk_030009DC;
    b = sub_0802F5C0(gUnk_03000B54);
    ma = a % 10;
    mb = b % 10;
    if ((b & 1) == 0 && (a & 1) == 0) {
        if (mb == 4 || ma == 4) {
            gUnk_030000D0->xA = 5;
            gUnk_030000D0->xB = 0xb;
        } else {
            gUnk_030000D0->xA = 4;
            gUnk_030000D0->xB = 0xc;
        }
    } else {
        gUnk_030000D0->xA = 2;
        gUnk_030000D0->xB = 5;
    }
    gUnk_030000D4->x0 = 0;
    switch (sub_0804A244() % 6) {
    case 0:
        gUnk_030000D8[0].kind = 1;
        gUnk_030000D8[1].kind = gUnk_030000D0->xA;
        gUnk_030000D8[2].kind = 3;
        break;
    case 1:
        gUnk_030000D8[0].kind = 3;
        gUnk_030000D8[1].kind = 1;
        gUnk_030000D8[2].kind = gUnk_030000D0->xA;
        break;
    case 2:
        gUnk_030000D8[0].kind = gUnk_030000D0->xA;
        gUnk_030000D8[1].kind = 3;
        gUnk_030000D8[2].kind = 1;
        break;
    case 3:
        gUnk_030000D8[0].kind = 1;
        gUnk_030000D8[1].kind = 3;
        gUnk_030000D8[2].kind = gUnk_030000D0->xA;
        break;
    case 4:
        gUnk_030000D8[0].kind = 3;
        gUnk_030000D8[1].kind = gUnk_030000D0->xA;
        gUnk_030000D8[2].kind = 1;
        break;
    case 5:
    default:
        gUnk_030000D8[0].kind = gUnk_030000D0->xA;
        gUnk_030000D8[1].kind = 1;
        gUnk_030000D8[2].kind = 3;
        break;
    }
    tab[0] = &gUnk_0885C4C4;
    tab[1] = &gUnk_0885C4C4;
    tab[2] = &gUnk_0885C4C4;
    tab[3] = (void *)0x0885D720;
    sub_08032F24(tab, 2);
    *(volatile u16 *)0x04000000 = 0x1940;
    gUnk_030000CC = sub_08006968(&gUnk_0885C4C4);
    fill = 0xa0;
    DMA3_SET(&fill, 0x07000000, 0x81000100);
    sub_08029CDC(gUnk_0885C4C4.x30, gUnk_0885C4C4.x32, gUnk_0885C4C4.x34);
    fill = 0;
    CpuSet(&fill, (void *)gUnk_0885C4C4.x40, ((gUnk_0885C4C4.x44 - gUnk_0885C4C4.x40) << 10 >> 11) | 0x01000000);
    gUnk_030000D4->x8 = gUnk_03001930;
    gUnk_030000D4->xC = sub_0800F0C4(0x082EBE60, &gUnk_03001930, &gUnk_0300192C, 0x200);
    sub_0800F0C4(0x082ECB40, &gUnk_03001930, &gUnk_0300192C, 0x280);
    gUnk_030000D4->state = 0;
    gUnk_030000DC = gUnk_08079878[gUnk_030000D4->state];
    gUnk_030000E0 = gUnk_080798B0[gUnk_030000D4->state];
    gUnk_030000D0->x0 = 4;
    gUnk_030000D4->timer = 0x14;
    gUnk_030000D4->x3 = 0x54;
    gUnk_030000D0->x1 = 0xff;
    gUnk_030000D0->x9 = 0;
    gUnk_030000D8[0].x1 = 0x10;
    gUnk_030000D8[0].x2 = 0x10;
    gUnk_030000D8[0].x3 = 0x10;
    gUnk_030000D8[0].x4 = 0x45;
    gUnk_030000D8[0].x5 = 1;
    gUnk_030000D8[0].x6 = 8;
    gUnk_030000D8[1].x1 = 0x58;
    gUnk_030000D8[1].x2 = 0x58;
    gUnk_030000D8[1].x3 = 0x58;
    gUnk_030000D8[1].x4 = 0x45;
    gUnk_030000D8[1].x5 = 1;
    gUnk_030000D8[1].x6 = 6;
    gUnk_030000D8[2].x1 = 0xa0;
    gUnk_030000D8[2].x2 = 0xa0;
    gUnk_030000D8[2].x3 = 0xa0;
    gUnk_030000D8[2].x4 = 0x45;
    gUnk_030000D8[2].x5 = 1;
    gUnk_030000D8[2].x6 = 7;
    gUnk_030000D0->x3 = 0;
    gUnk_030000D4->x4 = 0;
    gUnk_030000D0->x4 = 0;
    gUnk_030000D0->x5 = 0;
    gUnk_030000D0->x6 = 1;
    gUnk_030000D0->x7 = 0;
    gUnk_030000D0->x8 = 1;
    sub_08032788(9, 3);
}
