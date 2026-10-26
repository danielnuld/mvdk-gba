/* NONMATCHING: structure right; register/spill allocation differs (same as sub_08003EBC: ROM frame 0x20, act pointer and cell kept in other regs) */
#include "global.h"

struct XY {
    s32 x;
    s32 y;
};

struct Rec {
    u16 tile;
    u16 x02;
    s16 x;
    s16 y;
};

struct Blk {
    u8 pad_00[0x18];
    u16 count;
    u8 pad_1A[2];
    u16 off;
};

struct Act {
    u8 pad_00[4];
    u8 type;
};

struct Cell {
    u8 pad_00[0xC];
    u16 id;
    u8 x0E : 7;
    u8 x0E7 : 1;
    u8 x0F;
};

extern u8 *gUnk_0807820C;
extern u8 *gUnk_08078210;
extern s16 gUnk_03001720;
extern s16 gUnk_0300170C;
extern u8 gUnk_030008E8;
extern u8 gUnk_030009EC;

void sub_08001BA4(struct XY *xy, struct Blk *b);
void sub_0803E764(void);

#define PAINT(b) \
    dst = gUnk_0807820C + 0x800C; \
    r = (struct Rec *)((u8 *)(b) + ((b)->off + 0x20)); \
    end = r + (b)->count; \
    for (; r < end; r++) { \
        *(u16 *)(dst + (((((r->y + xy.y) >> 5) << (gUnk_030008E8 + 5)) + ((r->y + xy.y) & 0x1F)) * 0x20 + ((r->x + xy.x) >> 5) * 0x400 + ((r->x + xy.x) & 0x1F)) * 2) = r->tile; \
    }

void sub_08003B78(u8 flag)
{
    s16 w, h, i, j;
    struct XY xy;
    struct XY *pxy;
    u32 id;

    w = gUnk_03001720 >> 3;
    h = gUnk_0300170C >> 3;
    for (j = 0; j < h; j++) {
        pxy = &xy;
        for (i = 0; i < w; i++) {
            id = *(u16 *)(gUnk_0807820C + 0x600C + (j * 64 + i) * 2);
            if (id != 0) {
                struct Cell *c = (struct Cell *)(gUnk_0807820C + (id - 1) * 4);
                u32 fl = c->id;
                u8 *tab = gUnk_08078210 + 0x108;
                u32 *pp = (u32 *)(tab + (fl - 1) * 4);
                struct Act *a = (struct Act *)*pp;
                struct Blk *b;
                struct Rec *r, *end;
                u8 *dst;

                if (fl & 0x8000)
                    continue;
                if (a->type == 0x0A) {
                    xy.x = c->x0E;
                    pxy->y = c->x0F;
                    if (flag == 0)
                        b = *(struct Blk **)(tab + (fl + 3) * 4);
                    else
                        b = (struct Blk *)*pp;
                    PAINT(b)
                    sub_08001BA4(&xy, b);
                } else if (a->type == 0x0B) {
                    xy.x = c->x0E;
                    pxy->y = c->x0F;
                    if (flag == 0)
                        b = *(struct Blk **)(tab + (fl - 5) * 4);
                    else
                        b = (struct Blk *)*pp;
                    PAINT(b)
                    sub_08001BA4(&xy, b);
                } else if (a->type == 0x39) {
                    xy.x = c->x0E;
                    pxy->y = c->x0F;
                    if (flag == 0)
                        b = *(struct Blk **)(tab + (fl - 7) * 4);
                    else
                        b = *(struct Blk **)(tab + (fl - 3) * 4);
                    PAINT(b)
                    sub_08001BA4(&xy, b);
                } else if (a->type == 0x3A) {
                    xy.x = c->x0E;
                    pxy->y = c->x0F;
                    if (flag == 0)
                        b = *(struct Blk **)(tab + (fl + 1) * 4);
                    else
                        b = *(struct Blk **)(tab + (fl - 3) * 4);
                    PAINT(b)
                    sub_08001BA4(&xy, b);
                }
            }
        }
    }
    gUnk_030009EC = 1;
    sub_0803E764();
}
