/* NONMATCHING: structure and values follow the ROM (10 tile DMA loads, 6 descriptor loads, 7-entry loop, tail), registers differ: ROM keeps cur in r6 and the global addresses in sl/sb/ip/r8, we spill cur and hold the DMA count in sl */
#include "global.h"

struct Ent {
    u8 b0;
    u8 pad[0x23];
};

struct Desc {
    u8 pad0[4];
    u16 x4;
    u16 x6;
    u16 x8;
    u8 padA[2];
    struct Ent *xC;
    u32 x10;
    u8 *x14;
};

struct Cur {
    u8 pad[8];
    u16 x8;
    u16 xA;
    u16 xC;
    u16 xE;
    u16 x10;
    u16 x12;
    u16 x14;
    u16 x16;
    u16 x18;
    u16 x1A;
    u16 x1C;
    u16 x1E;
    u16 x20;
    u16 x22;
    u16 x24;
    u16 x26;
    u16 x28;
    u16 x2A[7];
};

extern u16 gUnk_0300192C;
extern u16 gUnk_03001930;
extern struct Cur *gUnk_03000094;
extern s8 gUnk_0300008A;
extern s8 gUnk_03000088;
extern s8 gUnk_03000085;
extern u8 gUnk_03000086;
extern u8 gUnk_03000087;
extern s8 gUnk_03000081;
extern u8 gUnk_03000082;
extern struct Ent gUnk_085C7A78[];
extern struct Ent gUnk_085E2870[];
extern struct Ent gUnk_085E2F00[];
extern struct Ent gUnk_085E90D0[];
extern struct Ent gUnk_085E1F2C[];
extern u8 gUnk_085CD848[];
extern u8 gUnk_085CE074[];
extern u8 gUnk_085C7D08[];
extern u8 gUnk_085E2B00[];
extern u8 gUnk_085E3190[];
extern u8 gUnk_085E9360[];
extern u8 gUnk_085C2588[];
extern u8 gUnk_085C2634[];
extern u8 gUnk_085E200C[];
extern u8 gUnk_085E1C2C[];
extern struct Desc gUnk_080793B4;
extern struct Desc gUnk_08079414;
extern struct Desc gUnk_08079474;
extern struct Desc gUnk_08079384;
extern struct Desc gUnk_080793E4;
extern struct Desc gUnk_08079444;
extern struct Desc gUnk_08078C1C[];
extern struct Desc gUnk_08078B74[];
extern struct Desc gUnk_08078CF4[];
extern struct Desc gUnk_08078CC4[];

#define DMA3_SET(src, dst, ctrl) \
    dma[0] = (u32)(src);         \
    dma[1] = (u32)(dst);         \
    dma[2] = (ctrl);             \
    dma[2];

#define LOAD_TILES(src, words, field)                                     \
    DMA3_SET(src, 0x06010000 + gUnk_0300192C, 0x84000000 | (words));      \
    c->field = gUnk_03001930;                                             \
    gUnk_03001930 += (words) / 8;                                         \
    gUnk_0300192C += (words) * 4;

#define LOAD_DESC(d, idx, dst)                                                              \
    DMA3_SET((u32)(d)->x14 + (d)->xC[idx].b0 * (d)->x4 * 4, 0x06010000 + gUnk_0300192C, \
             ((d)->x8 >> 2) | 0x84000000);                                                  \
    dst = gUnk_03001930;                                                                    \
    gUnk_03001930 += (d)->x6;                                                               \
    gUnk_0300192C += (d)->x8;

void sub_0801A7D8(void)
{
    volatile u32 *dma = (volatile u32 *)0x040000D4;
    struct Cur *c;
    s32 flag;
    s16 j;

    DMA3_SET(gUnk_085CD848, 0x06010000 + gUnk_0300192C, 0x84000200);
    c = gUnk_03000094;
    c->x10 = gUnk_03001930;
    gUnk_03001930 += 0x40;
    gUnk_0300192C += 0x800;
    LOAD_TILES(gUnk_085CE074, 0x200, x12);
    LOAD_TILES(gUnk_085C7D08 + (gUnk_085C7A78[gUnk_0300008A].b0 << 11), 0x200, x14);
    LOAD_TILES(gUnk_085E2B00 + (gUnk_085E2870[gUnk_03000088].b0 << 8), 0x40, x8);
    LOAD_TILES(gUnk_085E3190 + (gUnk_085E2F00[gUnk_03000088].b0 << 8), 0x40, xA);
    LOAD_TILES(gUnk_085E9360 + (gUnk_085E90D0[gUnk_03000088].b0 << 10), 0x100, xC);
    LOAD_TILES(gUnk_085C2588, 0x20, x16);
    LOAD_TILES(gUnk_085C2634, 0x20, x18);
    LOAD_TILES(gUnk_085E200C + (gUnk_085E1F2C[gUnk_03000085].b0 << 7), 0x20, x1A);
    LOAD_TILES(gUnk_085E1C2C, 0x20, x1C);
    LOAD_DESC(&gUnk_080793B4, gUnk_03000086, c->x1E);
    LOAD_DESC(&gUnk_08079414, gUnk_03000087, gUnk_03000094->x20);
    LOAD_DESC(&gUnk_08079474, gUnk_03000086, gUnk_03000094->x22);
    LOAD_DESC(&gUnk_08079384, 0, gUnk_03000094->x24);
    LOAD_DESC(&gUnk_080793E4, 0, gUnk_03000094->x26);
    LOAD_DESC(&gUnk_08079444, 0, gUnk_03000094->x28);
    if (gUnk_03000082 == 2 || gUnk_03000082 == 3 || gUnk_03000082 == 5) {
        flag = gUnk_03000081 == 1;
        for (j = 0; j <= 6; j++) {
            LOAD_DESC(&gUnk_08078C1C[j], (u8)j, gUnk_03000094->x2A[j]);
        }
        LOAD_DESC(&gUnk_08078CF4[flag], flag, gUnk_03000094->xE);
    } else {
        flag = gUnk_03000081 == 6;
        for (j = 0; j <= 6; j++) {
            LOAD_DESC(&gUnk_08078B74[j], (u8)j, gUnk_03000094->x2A[j]);
        }
        LOAD_DESC(&gUnk_08078CC4[flag], flag, gUnk_03000094->xE);
    }
}
