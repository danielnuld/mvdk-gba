/* NONMATCHING: control flow and expression order now follow the ROM (rotated while, s++ after cx = x0 / in the for init, glyph offset in its own local). Left: the ROM hoists flags & 0x10 out of the outer loop into its own stack slot (loop.c: ours "not desirable", 26*2*2 < 115 insns) and gives the high registers out as s=sl, gl=sb, xe=r8 (ours s=r8, gl=sl, xe=sb) */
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

u32 sub_08034928(u8 *dst, u8 *s, u8 *end, s32 x0, s32 width, s32 x, s32 y, s32 stride, u32 flags)
{
    s32 lh, cy, sh, mask, cx;
    s32 w;

    sh = gUnk_03001770.x14;
    mask = gUnk_03001770.x16;
    lh = gUnk_03001770.src[0xB];
    cx = x;
    cy = y;

    while (s != end && *s != 0) {
        if (*s == 10) {
            cy += lh;
            cx = x0;
            s++;
            if (flags & 0x10) {
                LineWidth(s, &w);
                cx += (width - w) >> 1;
            }
        } else {
            u32 go = gUnk_03001770.x10[*s] * 8 + 0xC;
            struct Glyph *gl = (struct Glyph *)(go + (u32)gUnk_03001770.src);
            s32 xe = gl->w + cx;
            s32 ye = lh + cy;
            u8 *bm = gUnk_03001770.src + gl->off;
            s32 row, col;

            for (row = cy, s++; row < ye; row++) {
                for (col = cx; col < xe; col++, bm++) {
                    s32 idx = ((col >> sh) << (sh + 3)) + (row >> 3) * stride + ((col & mask) + ((row & 7) << sh));
                    s32 pix = *bm;
                    s32 odd = (idx & 1) * 8;
                    u32 m;
                    u16 *p;

                    pix <<= odd;
                    m = (u32)(0xFF0000 << (8 - odd)) >> 16;
                    p = (u16 *)(dst + ((idx >> 1) << 1));

                    *p = (*p & m) | pix;
                }
            }
            cx += gl->w;
        }
    }
    return (cx & 0xFFFF) | ((cy & 0xFFFF) << 16);
}
