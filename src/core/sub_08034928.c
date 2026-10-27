#include "global.h"

struct Glyph {
    s32 off;
    s32 w;
};

struct Ctx {
    u8 *src;
    u8 *x04;
    u32 x08;
    u16 *x0C;
    u16 *x10;
    u8 x14;
    u8 x15;
    u8 x16;
    u8 pad17;
    u16 x18;
};
extern struct Ctx gUnk_03001770;

static inline u8 *LineWidth(u8 *str, s32 *out)
{
    s32 w = 0;
    u8 *s = str;

    while (*s != 0 && *s != 10) {
        w += ((struct Glyph *)(gUnk_03001770.x10[*s] * 8 + 0xC + (u32)gUnk_03001770.src))->w;
        s++;
    }
    *out = w;
    return s;
}

u32 sub_08034928(u8 *dst, u8 *str, u8 *end, s32 x0, s32 width, s32 x, s32 y, s32 stride, u32 flags)
{
    s32 lh, cy, sh, mask, cx;
    s32 w;
    s32 ye;
    u32 f;
    u8 *p;
    u8 *s;

    sh = gUnk_03001770.x14;
    mask = gUnk_03001770.x16;
    lh = gUnk_03001770.src[0xB];
    cx = x;
    cy = y;

    p = str;
    if (p != end && *p != 0) {
        f = flags & 0x10; /* hoisted: loop.c won't, so it is written out */
        while (p != end && *p != 0) {
            if (*p == 10) {
                cy += lh;
                cx = x0;
                s = p + 1;
                if (f) {
                    LineWidth(s, &w);
                    cx += (width - w) >> 1;
                }
            } else {
                u32 go = gUnk_03001770.x10[*p] * 8 + 0xC;
                struct Glyph *gl = (struct Glyph *)(go + (u32)gUnk_03001770.src);
                s32 xe = gl->w + cx;
                u8 *bm;
                s32 row, col;

                ye = lh + cy;
                bm = gUnk_03001770.src + gl->off;

                for (row = cy, s = p + 1; row < ye; row++) {
                    for (col = cx; col < xe; col++, bm++) {
                        s32 idx, pix, odd;
                        u32 m;
                        u16 *d;
                        s32 v;
                        s32 t = ((col >> sh) << (sh + 3)) + (row >> 3) * stride;

                        idx = (col & mask) + ((row & 7) << sh);
                        idx += t;
                        pix = *bm;
                        odd = (u8)(idx & 1) * 8;
                        pix <<= odd;
                        m = (u32)(0xFF0000 << (8 - odd)) >> 16;
                        d = (u16 *)(dst + ((idx >> 1) << 1));
                        v = *d & m;
                        *d = v | pix;
                    }
                }
                cx += gl->w;
            }
            do { p = s; } while (0);
        }
    }
    return (cx & 0xFFFF) | ((cy & 0xFFFF) << 16);
}
