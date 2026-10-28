#include "global.h"

struct E {
    u8 pad[0x14];
};

struct B {
    u8 pad_00[0xC];
    u8 *xC;
};

struct P {
    struct B *x00;
    u8 pad_04[6];
    s16 x0A;
    u8 x0C;
    u8 pad_0D[7];
    struct B *x14;
    u8 pad_18[6];
    s16 x1E;
    u8 pad_20[0xB4 - 0x20];
    s32 xB4;
    s32 xB8;
    s32 xBC;
    s32 xC0;
    u8 pad_C4[6];
    u8 xCA;
    u8 pad_CB[5];
    s32 xD0;
    u8 xD4[1];
};

struct Q {
    u8 pad_00[0x1C];
    u32 x1C[12];
};

struct R {
    u8 pad_00[8];
    u8 x08;
};

struct X {
    u8 pad_00[0x44];
    u32 x44;
};

extern struct P *gUnk_030001C4;
extern struct X gUnk_087DED6C;
extern u32 gUnk_0807CA88[];
extern s16 gUnk_0807CA90[];
extern u8 gUnk_0807684C[];
extern u8 gUnk_0807689C[];
extern u8 gUnk_0807CA2C[];
extern struct Q *gUnk_0807CA94;
extern struct R **gUnk_0807CA98;
extern u16 gUnk_03000EA0[];

#define DMA3_SET(src, dst, ctrl)                        \
    {                                                   \
        volatile u32 *dma = (volatile u32 *)0x040000D4; \
        dma[0] = (u32)(src);                            \
        dma[1] = (u32)(dst);                            \
        dma[2] = (ctrl);                                \
        dma[2];                                         \
    }

s32 sub_08029C20(void);
void sub_0801B2CC(u32);
void sub_080351E0(void);
void sub_08028128(void *);
void sub_080281C8(void *, s32, s32, u16 *, u32);
void sub_0802E780(s32, s32);
void sub_08034CCC(void *, u32, u32, s32, u32);
void sub_08035108(u16 *);
s32 sub_0802F108(s32);
void sub_0801B4BC(void);

void sub_0802E888(void)
{
    volatile u32 v;
    u16 w;
    u32 tiles;
    u32 arg;
    struct P *p;
    struct P *p2;
    s32 i, o, j, k, m;
    s32 a, b;
    u16 *ptr;
    u32 d0, d1, e0, e1;
    s32 n, t;

    do { do { asm("" : "=l"(d0), "=l"(d1)); } while (0); } while (0);
    w = 0;
    v = 0xA0;
    DMA3_SET(&v, gUnk_03000EA0, 0x85000100);
    p = gUnk_030001C4;
    p->x0C = p->xCA + 1;
    if (sub_08029C20() == 0) {
        u32 st = gUnk_030001C4->xBC;
        if (st <= 1) {
            sub_0801B2CC(*(u32 *)(p->x00->xC + p->x0A * 0x24 + 8));
        } else if (st != 2) {
            if (st == 3) {
                sub_0801B2CC(*(u32 *)(gUnk_030001C4->x14->xC + gUnk_030001C4->x1E * 0x24 + 8));
            } else if (st == 6) {
                sub_0801B2CC(*(u32 *)(gUnk_030001C4->x14->xC + gUnk_030001C4->x1E * 0x24 + 8));
            }
        }
    }
    do { do { asm("" :: "l"(d0), "l"(d1)); } while (0); } while (0);
    tiles = gUnk_087DED6C.x44;
    do { asm("" : "=l"(e0), "=l"(e1)); } while (0);
    sub_080351E0();
    {
        struct P **pt = &gUnk_030001C4;
        for (o = 0, i = 8; i >= 0; o += 0x14, i--)
            sub_08028128((u8 *)*pt + o);
    }
    do { asm("" :: "l"(e0), "l"(e1)); } while (0);
    {
    struct P *p = gUnk_030001C4;
    if (p->xBC == 0)
        goto a0;
    if (p->xBC == 2)
        goto c;
    if (p->xBC != 3)
        goto d;
    goto c;
  a0:
        {
            s32 x = (p->xC0 & 3) * 5 + 8;
            s32 y = (p->xC0 >> 2) * 5 + 1;
            asm("" : "=r"(b) : "0"(y));
            sub_080281C8(p, x * 8, y * 8, &w, 1);
            asm("" :: "r"(b));
        }
  c:
        sub_0802E780(gUnk_030001C4->xC0, 0);
    goto e;
  d:
        sub_0802E780(0, 1);
        if (gUnk_030001C4->xBC == 1) {
            s32 y;
            a = 1;
            y = gUnk_030001C4->xB4 * 5 + 4;
            asm("" : "=r"(b) : "0"(y));
            sub_080281C8(gUnk_030001C4, 8, y * 8, &w, a);
            asm("" :: "r"(b));
            sub_08034CCC((void *)gUnk_0807CA88[gUnk_030001C4->xB4], 0xFFFF8001, 0x8D, -1, 3);
        }
  e:;
    }
    p2 = gUnk_030001C4;
    switch (p2->xBC) {
    case 3:
        sub_080281C8((u8 *)p2 + 0x14, gUnk_0807CA90[p2->xB4], 0x50, &w, 1);
        sub_08034CCC(gUnk_030001C4->xD4, 0xFFFF8001, 0x3A, -1, 0x12);
        break;
    case 4:
    case 5:
        break;
    case 6:
        sub_080281C8((u8 *)p2 + 0x14, 0x5C, 0x60, &w, 1);
        sub_08034CCC(gUnk_0807684C, 0xFFFF8001, 0x20, -1, 0x12);
        sub_08034CCC(gUnk_0807689C, 0xFFFF8001, 0x6D, -1, 2);
        break;
    }
    sub_08035108(&w);
    for (j = 0; j <= 11; j++) {
        u32 col;

        a = (j & 3) * 5 + 9;
        b = (j >> 2) * 5 + 2;
        ptr = (u16 *)(tiles + (b * 0x20 + a) * 2);
        if (sub_0802F108(j) == 0) {
            col = gUnk_0807CA2C[2];
        } else {
            arg = gUnk_030001C4->xD0;
            if (j == gUnk_030001C4->xC0) {
                arg = 0;
            } else if (gUnk_030001C4->xBC == 3) {
                continue;
            }
            k = 3;
            a *= 8;
            b *= 8;
            a += 3;
            b += 0x11;
            if ((gUnk_0807CA94->x1C[j] & 7) == 7 && j == gUnk_030001C4->xC0)
                k = 6;
            for (m = 0; m <= 2; m++, k++, a += 9) {
                if (gUnk_0807CA94->x1C[j] & (1 << m))
                    sub_080281C8((u8 *)gUnk_030001C4 + k * 0x14, a, b, &w, arg);
                asm("" :: "r"(m));
            }
            col = gUnk_0807CA2C[(gUnk_0807CA98[j]->x08 + 2) * 2];
        }
        col <<= 12;
        for (n = 0; n <= 3; n++, ptr += 0x20) {
            u16 *q = ptr;
            for (t = 0; t < 4; t++, q++)
                *q = (*q & 0xFFF) | col;
            asm("" :: "r"(a)); asm("" :: "r"(a)); asm("" :: "r"(a));
            asm("" :: "r"(a)); asm("" :: "r"(a)); asm("" :: "r"(a));
            asm("" :: "r"(b));
        }
    }
    sub_0801B4BC();
    DMA3_SET(gUnk_03000EA0, 0x07000000, 0x84000100);
    DMA3_SET((u8 *)gUnk_030001C4 + 0xF4, *(u32 *)((u8 *)gUnk_030001C4 + 0x8F4), 0x80000400);
}
