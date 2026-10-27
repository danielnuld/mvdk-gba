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
    struct Cell t0[2];
    struct Cell x31C[6];
    struct Cell x34C[6];
};

extern struct Ctx *gUnk_08078900;
extern u8 *gUnk_080788F4;
extern s8 gUnk_03000BB4;

u16 sub_0802F1C0(u8 a);

u16 sub_0801095C(u8 a, u8 b, u8 c)
{
    struct Ctx *p = gUnk_08078900 + *gUnk_080788F4;

    if (gUnk_03000BB4 != 0)
        return sub_0802F1C0(b);
    if (c == 0) {
        if (b == 0xC)
            return p->a[a * 8 + 6].v;
        if (b == 0xD)
            return p->a[a * 8 + 7].v;
        b >>= 1;
        return p->a[a * 8 + b].v;
    }
    if (c == 1)
        return p->b[a * 8 + b].v;
    if (c == 4)
        return 0;
    if (c == 5)
        return 0;
    if (c == 2)
        return p->x31C[a].v;
    if (c == 3)
        return p->x34C[a].v;
}
