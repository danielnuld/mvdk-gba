/* NONMATCHING: rewritten around the Line() inline of sub_0803525C (matches the centring pass); the ROM loops run row from y to lh + y and col from x to w + x with more state spilled (frame 0x30 vs ours 0x24), and computes s + 1 and the loop ends before the bitmap pointer */
#include "global.h"

struct Ent {
    s16 x00;
    s16 x02;
    u8 pad04[2];
    u16 x06;
    u8 pad08[4];
    u32 x0C;
    u32 x10;
    u32 x14;
    u32 x18;
    s16 x1C;
    s16 x1E;
    s16 x20;
    u8 pad22[2];
    s16 x24;
    u8 pad26[2];
    s32 x28;
};

struct Ctx {
    u8 *src;
    u32 x04;
    u32 x08;
    u32 x0C;
    u16 *x10;
    u8 x14;
    u8 x15;
    u8 x16;
    u8 pad17;
    u16 x18;
    u8 pad1A[2];
    struct Ent *x1C;
    s32 x20;
    u32 x24;
    u16 x28;
    u16 x2A;
};
extern struct Ctx gUnk_03001770;

static inline u8 *Line(u8 *str, s32 *out)
{
    s32 n = 0;
    u8 *s = str;

    if (*s != 0 && *s != 10) {
        do {
            n += *(s32 *)((gUnk_03001770.x10[*s] << 3) + (u32)gUnk_03001770.src + 0x10);
            s++;
        } while (*s != 0 && *s != 10);
    }
    *out = n;
    return s;
}

u32 sub_08034928(u8 *dst, u8 *s, u8 *end, s32 x0, s32 width, s32 x, s32 y, s32 stride, u32 flags)
{
    s32 sh = gUnk_03001770.x14;
    s32 mask = gUnk_03001770.x16;
    s32 lh = gUnk_03001770.src[0xB];
    s32 cx = x;
    s32 cy = y;
    s32 w;

    while (s != end && *s != 0) {
        if (*s == 10) {
            cy += lh;
            cx = x0;
            s++;
            if (flags & 0x10) {
                Line(s, &w);
                cx += (width - w) >> 1;
            }
        } else {
            s32 *gl = (s32 *)((gUnk_03001770.x10[*s] << 3) + 0xC + (u32)gUnk_03001770.src);
            u8 *bm = gUnk_03001770.src + gl[0];
            s32 r;
            s32 c;

            for (r = 0; r < lh; r++) {
                for (c = 0; c < gl[1]; c++) {
                    s32 px = cx + c;
                    s32 py = cy + r;
                    s32 idx = (px & mask) + ((py & 7) << sh) + ((px >> sh) << (sh + 3)) + (py >> 3) * stride;
                    s32 odd = (idx & 1) * 8;
                    u16 *p = (u16 *)(dst + ((idx >> 1) << 1));

                    *p = (*p & ((0xFF0000 << (8 - odd)) >> 16)) | (*bm << odd);
                    bm++;
                }
            }
            s++;
            cx += gl[1];
        }
    }
    return (cx & 0xFFFF) | ((cy & 0xFFFF) << 16);
}
