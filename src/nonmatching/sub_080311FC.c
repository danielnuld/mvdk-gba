/* NONMATCHING: the ROM recomputes (e>>24&15)*6 for each of the three table reads; ours CSEs it */
#include "global.h"

struct Map {
    s32 head;
    u8 pad[0x4008];
    u16 l0[0x1000];
    u16 l1[0x1000];
    u16 l2[0x1000];
};

struct Pal {
    u16 x00[8];
    u16 x10[3];
    u16 x16[3];
    s32 x1C;
};

struct Cell {
    u32 pad:24;
    u32 k:4;
    u32 pal:4;
};

extern struct Map *gUnk_0807820C;
extern s16 gUnk_0807DC70[];
extern u8 gUnk_0807DC88[];
extern u16 gUnk_03000E60;
extern struct Pal gUnk_03000210[];

u32 sub_080064B0(s32 x, s32 y);

static inline s32 T(u32 k, s32 f)
{
    return gUnk_0807DC70[k * 3 + f];
}

void sub_080311FC(struct Cell *e, s32 mode)
{
    u16 *a = gUnk_0807820C->l0;
    u16 *b = gUnk_0807820C->l2;
    u32 x = ((u8 *)e)[0];
    u32 y = ((u8 *)e)[1];
    s32 pos = y * 64 + x;
    s32 step = T(e->k, 0);
    s32 dx = T(e->k, 1);
    s32 dy = T(e->k, 2);
    u32 fill;
    u32 alt;
    u32 col;
    s32 i;
    u16 *p;

    if (mode == 0) {
        col = gUnk_03000E60;
        fill = 0;
        b[sub_080064B0(x, y)] = gUnk_03000210[e->pal].x00[(e->k << 1) + 1];
        pos += step;
        x += dx;
        y += dy;
        i = 0;
        if (i < ((u8 *)e)[2]) {
            p = &a[pos];
            for (; i < ((u8 *)e)[2]; i++) {
                u32 idx = sub_080064B0(x, y);
                *p = fill;
                b[idx] = col;
                x += dx;
                y += dy;
                p += step;
            }
        }
    } else {
        col = gUnk_0807DC88[e->k];
        if (mode == 2) {
            col = gUnk_03000210[e->pal].x10[col];
            alt = gUnk_03000210[e->pal].x10[2];
            fill = 0xF;
            b[sub_080064B0(x, y)] = gUnk_03000210[e->pal].x00[e->k << 1];
        } else {
            col = gUnk_03000210[e->pal].x16[col];
            alt = gUnk_03000210[e->pal].x16[2];
            fill = 0;
        }
        pos += step;
        x += dx;
        y += dy;
        i = 0;
        if (i < ((u8 *)e)[2]) {
            p = &a[pos];
            for (; i < ((u8 *)e)[2]; i++) {
                u32 idx = sub_080064B0(x, y);
                u32 cur = *p;
                if (cur == 0) {
                    *p = fill;
                    b[idx] = col;
                } else if (cur == fill) {
                    if (b[idx] != col)
                        b[idx] = alt;
                }
                x += dx;
                y += dy;
                p += step;
            }
        }
    }
}
