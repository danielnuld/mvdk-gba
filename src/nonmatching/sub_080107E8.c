/* NONMATCHING: param copies/register allocation (a,b,c each duplicated in ROM) and shared idx tail in mode 0 not reproduced */
#include "global.h"

struct Ctx {
    u8 b[0x37C];
};

struct Unk03000B90 {
    u8 pad_00[0x20];
    u32 x20;
};

extern struct Ctx *gUnk_08078900;
extern u8 *gUnk_080788F4;
extern s8 gUnk_03000BB4;
extern s8 gUnk_03000B80;
extern u32 gUnk_03000B6C;
extern u32 gUnk_03000B4C;
extern struct Unk03000B90 gUnk_03000B90;

void sub_0802F1AC(u8 a, u16 b);

void sub_080107E8(u8 a, u8 b, u16 c)
{
    u8 *x = gUnk_08078900[*gUnk_080788F4].b;
    u8 *p;
    u16 *q;
    u32 flags;
    s32 mode;

    if (gUnk_03000BB4 != 0) {
        sub_0802F1AC(b, c);
        return;
    }
    gUnk_03000B6C = 0;
    mode = gUnk_03000B80;
    if (mode == 0) {
        flags = gUnk_03000B90.x20;
        if (flags & 1)
            p = x + (a * 8 + 6) * 8;
        else if (flags & 2)
            p = x + (a * 8 + 7) * 8;
        else
            p = x + (a * 8 + (b >> 1)) * 8;
        if (*(u16 *)(p + 0xC) <= c) {
            *(u16 *)(p + 0xC) = c;
            gUnk_03000B4C = c;
            p[0x13] |= 0x40;
            return;
        }
        gUnk_03000B4C = c;
    } else if (mode == 1) {
        p = x + (a * 8 + b) * 8;
        q = (u16 *)(p + 0x18C);
        if (*q <= c) {
            *q = c;
            gUnk_03000B4C = c;
            p[0x193] |= 0x40;
            return;
        }
        gUnk_03000B4C = c;
    } else if (mode == 2) {
        p = x + a * 8;
        q = (u16 *)(p + 0x31C);
        if (*q <= c) {
            *q = c;
            gUnk_03000B4C = c;
            p[0x323] |= 0x40;
            return;
        }
        gUnk_03000B4C = c;
    } else if (mode == 3) {
        p = x + a * 8;
        q = (u16 *)(p + 0x34C);
        if (*q <= c) {
            *q = c;
            gUnk_03000B4C = c;
            p[0x353] |= 0x40;
            return;
        }
        gUnk_03000B4C = c;
    } else {
        gUnk_03000B4C = 0;
    }
}
