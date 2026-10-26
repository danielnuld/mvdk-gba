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

void CpuSet(void *src, void *dst, u32 ctrl);
u32 sub_08034928(u8 *dst, u8 *s, u8 *end, s32 x0, s32 width, s32 x, s32 y, s32 stride, u32 flags);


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

static inline void Measure(u8 *str, s32 *pw, s32 *ph)
{
    s32 h = gUnk_03001770.src[0xB];
    s32 maxw = 0;
    s32 lw = 0;
    u8 *s = str;

    while (*s != 0) {
        s = LineWidth(s, &lw);
        if (lw > maxw)
            maxw = lw;
        if (*s == 0)
            break;
        if (*s == 10)
            h += gUnk_03001770.src[0xB];
        s++;
    }
    *pw = maxw << (3 - gUnk_03001770.x14);
    *ph = h;
}

void sub_08034AAC(u8 *s, s32 x, s32 y, s32 len, u32 flags)
{
    s32 h = gUnk_03001770.src[0xB];
    s32 w;
    s32 ty, stride, sh, n;
    u8 *dst;
    u32 pal;
    s32 pw, tx, off, row, col, bpt;
    u8 *end;
    u16 zero;
    u16 *zp;
    u16 *map;
    u32 t;

    pal = (flags << 28) >> 16;
    Measure(s, &w, &h);
    if (flags & 0x40)
        y -= h;
    pw = w >> (3 - gUnk_03001770.x14);
    w += x & 7;
    h += y & 7;
    w = (w + 7) & ~7;
    h = (h + 7) & ~7;
    w >>= 3;
    h >>= 3;
    tx = x >> 3;
    ty = y >> 3;
    n = w * h;
    x &= 7;
    y &= 7;
    sh = gUnk_03001770.x14;
    bpt = gUnk_03001770.x15;
    stride = bpt * w;
    dst = gUnk_03001770.x04 + bpt * gUnk_03001770.x18;
    zp = &zero;
    *zp = 0;
    CpuSet(zp, dst, ((bpt * n / 2) & 0x1FFFFF) | 0x1000000);
    end = s + len;
    if (len < 0)
        end = 0;
    if (flags & 0x10) {
        s32 lw;
        LineWidth(s, &lw);
        off = (pw - lw) >> 1;
    } else {
        off = 0;
    }
    x >>= 3 - sh;
    sub_08034928(dst, s, end, x, pw, off, y, stride, flags);
    map = gUnk_03001770.x0C;
    h += ty;
    w += tx;
    t = gUnk_03001770.x18;
    for (row = ty; row < h; row++)
        for (col = tx; col < w; col++, t++)
            map[row * 32 + col] = pal | t;
    gUnk_03001770.x18 += n;
}
