#include "global.h"

struct Glyph {
    s32 off;
    s32 w;
};

struct Ent {
    s16 x00;
    s16 x02;
    u8 x04;
    u8 x05;
    u16 x06;
    u16 x08;
    u8 pad0A[2];
    u32 x0C;
    u8 *x10;
    u8 *x14;
    u8 *x18;
    s16 x1C;
    s16 x1E;
    s16 x20;
    s16 x22;
    s16 x24;
    s16 x26;
    s32 x28;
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
    u8 pad1A[2];
    struct Ent *x1C;
    s32 x20;
    s32 x24;
    u16 x28;
    u16 x2A;
};
extern struct Ctx gUnk_03001770;
extern u16 gUnk_03001798;
extern u16 gUnk_0300192C;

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

s32 sub_08034CCC(u8 *s, s32 x, s32 y, s32 len, u32 flags)
{
    s32 isObj = 0;
    u16 *next = &gUnk_03001798;
    struct Ent *e;
    s32 w, h;
    s32 pw;
    u16 tmp;
    u16 *zp;

    if (flags & 0x20) {
        next = &gUnk_0300192C;
        isObj = 1;
    }
    e = &gUnk_03001770.x1C[gUnk_03001770.x20];
    e->x04 = flags & 0xF;
    e->x0C = flags;
    e->x00 = x;
    e->x02 = y;
    e->x18 = len >= 0 ? s + len : 0;
    if (gUnk_03001770.x20 < gUnk_03001770.x24) {
        if (e->x10 == s) {
            gUnk_03001770.x20++;
            if (isObj) {
                e->x06 = *next;
                *next += e->x28;
            } else {
                *next -= e->x28;
                e->x06 = *next;
            }
            e->x08 = e->x06 >> 5;
            goto pos;
        } else {
            u32 off = e->x05 * 8;
            u32 size = gUnk_03001770.x2A * 8 - off;
            volatile u32 *dma;

            zp = &tmp;
            *zp = 0xA0;
            dma = (volatile u32 *)0x040000D4;
            dma[0] = (u32)&tmp;
            dma[1] = 0x07000000 + off;
            dma[2] = (size >> 1) | 0x81000000;
            dma[2];
        }
    }
    e->x10 = s;
    e->x14 = s;
    e->x1E = 0;
    Measure(s, &w, &h);
    e->x26 = h;
    pw = w >> (3 - gUnk_03001770.x14);
    e->x24 = pw;
    w = (w + 7) & ~7;
    h = (h + 7) & ~7;
    w >>= 3;
    h >>= 3;
    e->x20 = w;
    e->x22 = h;
    e->x28 = w * h * gUnk_03001770.x15;
    if (flags & 0x10) {
        s32 lw;
        LineWidth(s, &lw);
        e->x1C = (pw - lw) >> 1;
    } else {
        e->x1C = 0;
    }
    if (isObj) {
        e->x06 = *next;
        *next += e->x28;
    } else {
        *next -= e->x28;
        e->x06 = *next;
    }
    e->x08 = e->x06 >> 5;
    gUnk_03001770.x20++;
pos:
    if (x == -0x7FFF)
        e->x00 = (0xF0 - (e->x24 << (3 - gUnk_03001770.x14))) >> 1;
    if (y == -0x7FFF)
        e->x02 = (0xA0 - e->x26) >> 1;
    if (flags & 0x20) {
        u8 *dst = (u8 *)0x06010000 + e->x06;
        u16 *z = &tmp;
        u32 r;

        *z = 0;
        CpuSet(z, dst, ((e->x28 / 2) & 0x1FFFFF) | 0x1000000);
        r = sub_08034928(dst, e->x14, e->x18, 0, e->x24, e->x1C, e->x1E, gUnk_03001770.x15 * e->x20, e->x0C);
        e->x14 = e->x18;
        e->x1C = r;
        e->x1E = r >> 16;
    }
    return e->x02 + e->x26;
}
