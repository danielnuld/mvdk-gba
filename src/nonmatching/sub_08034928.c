/* NONMATCHING: approximate; the ROM spills the arguments differently (prologue order, sh loaded as u8) and the logic is unverified */
#include "global.h"

struct Glyph {
    s32 off;
    s32 w;
};

struct TextCtx {
    u8 *base;
    u8 pad[0xC];
    u16 *map;
    s8 sh;
    u8 pad15;
    u8 mask;
};

extern struct TextCtx gUnk_03001770;

u32 sub_08034928(u8 *dst, u8 *s, u8 *end, s32 x0, s32 width, s32 x, s32 y, s32 stride, u32 flags)
{
    s32 sh = gUnk_03001770.sh;
    u32 mask = gUnk_03001770.mask;
    u32 lh = gUnk_03001770.base[0xB];

    if (s != end && *s != 0) {
        do {
            if (*s == 10) {
                y += lh;
                x = x0;
                s++;
                if (flags & 0x10) {
                    s32 sum = 0;
                    u8 *q = s;
                    if (*s != 0 && *s != 10) {
                        do {
                            sum += ((struct Glyph *)(gUnk_03001770.map[*q] * 8 + (u32)gUnk_03001770.base + 0xC))->w;
                            q++;
                        } while (*q != 0 && *q != 10);
                    }
                    x += (width - sum) >> 1;
                }
            } else {
                struct Glyph *gl = (struct Glyph *)(gUnk_03001770.map[*s] * 8 + 0xC + (u32)gUnk_03001770.base);
                s32 w = gl->w;
                u8 *bm = gUnk_03001770.base + gl->off;
                s32 row;
                s++;
                for (row = y; row < y + (s32)lh; row++) {
                    s32 col;
                    for (col = x; col < x + w; col++) {
                        u32 idx = (col & mask) + ((row & 7) << sh) + ((col >> sh) << (u8)(sh + 3))
                            + stride * (row >> 3);
                        u32 odd = idx & 1;
                        u16 *p = (u16 *)(dst + (((s32)idx >> 1) << 1));
                        *p = (*p & (u16)((0xFF0000 << ((8 - odd * 8) & 0xFF)) >> 16)) | (*bm << (odd * 8));
                        bm++;
                    }
                }
                x += gl->w;
            }
        } while (s != end && *s != 0);
    }
    return (x & 0xFFFF) | ((y & 0xFFFF) << 16);
}
