/* NONMATCHING: u8-parameter D() reproduces the per-read recomputation of k*6 and pal*32; pair struct for x00 gives k*4+2;
   left: register priorities - ROM keeps e in sb, b in sl and spills pos (sp+0, then step/dx/dy/fill/alt/a); ours keeps pos in sb, e in sl */
#include "global.h"

struct Map {
    s32 head;
    u8 pad[0x4008];
    u16 l0[0x1000];
    u16 l1[0x1000];
    u16 l2[0x1000];
};

struct Pal {
    struct { u16 a, b; } x00[4];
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
extern s16 gUnk_0807DC70[][3];
extern u8 gUnk_0807DC88[];
extern u16 gUnk_03000E60;
extern struct Pal gUnk_03000210[];

u32 sub_080064B0(s32 x, s32 y);

static inline u32 D(u8 k)
{
    return k;
}

void sub_080311FC(struct Cell *e, s32 mode)
{
    u32 x;
    u16 *p;
    u16 *b;
    s32 dy;
    u32 y;
    u16 *a;
    u32 col;
    s32 dx;
    u32 fill;
    u32 alt;
    s32 step;
    s32 pos;
    s32 i;

    a = gUnk_0807820C->l0;
    b = gUnk_0807820C->l2;
    x = ((u8 *)e)[0];
    y = ((u8 *)e)[1];
    pos = y * 64 + x;
    step = gUnk_0807DC70[D(e->k)][0];
    dx = gUnk_0807DC70[D(e->k)][1];
    dy = gUnk_0807DC70[D(e->k)][2];

    if (mode == 0) {
        col = gUnk_03000E60;
        fill = 0;
        b[sub_080064B0(x, y)] = gUnk_03000210[D(e->pal)].x00[e->k].b;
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
            col = gUnk_03000210[D(e->pal)].x10[col];
            alt = gUnk_03000210[D(e->pal)].x10[2];
            fill = 0xF;
            b[sub_080064B0(x, y)] = gUnk_03000210[D(e->pal)].x00[e->k].a;
        } else {
            col = gUnk_03000210[D(e->pal)].x16[col];
            alt = gUnk_03000210[D(e->pal)].x16[2];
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
