/* NONMATCHING: param copies: ROM keeps unmasked a in r0 and copies, b has an extra copy r7; registers only */
#include "global.h"

struct Cell {
    u16 v;
    u8 pad_02[5];
    u8 x07;
};

struct Ctx {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 pad_03;
    u32 x04;
    u32 x08;
    struct Cell a[48];
    struct Cell b[48];
    struct Cell t[14];
};

extern struct Ctx *gUnk_08078900;
extern u8 *gUnk_080788F4;
extern s8 gUnk_03000BB4;

u16 sub_0802F1C0(u8 a);

u16 sub_0801095C(u8 a, u8 b, u8 c)
{
    struct Ctx *p = gUnk_08078900 + *gUnk_080788F4;
    u16 r;

    if (gUnk_03000BB4 != 0) {
        r = sub_0802F1C0(b);
    } else if (c == 0) {
        if (b == 0xC)
            r = p->a[a * 8 + 6].v;
        else if (b == 0xD)
            r = p->a[a * 8 + 7].v;
        else
            r = p->a[a * 8 + (b >> 1)].v;
    } else if (c == 1) {
        r = p->b[a * 8 + b].v;
    } else if (c == 4 || c == 5) {
        r = 0;
    } else if (c == 2) {
        r = p->t[2 + a].v;
    } else if (c == 3) {
        r = p->t[8 + a].v;
    }
    return r;
}
