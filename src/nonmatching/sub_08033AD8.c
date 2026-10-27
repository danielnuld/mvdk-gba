/* NONMATCHING: 0x140 is a local w (the ROM rematerialises it, so x spills to [sp,#8] as in the ROM) and yhi is built in three statements (yy + w, - k, - 0x3C, not folded). Left: register allocation: ROM copies d to sb first, keeps &gUnk_030012A0 in r4 and ua in ip; ours gives w r4 instead of rematerialising it */
#include "global.h"

extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u32 gUnk_03001A1C;

void sub_08033440(void);

static inline void scrollX(s16 d)
{
    gUnk_030012A0 += d;
    sub_08033440();
}

static inline void scrollY(s16 d)
{
    gUnk_03001710 += d;
    sub_08033440();
}

u32 sub_08033AD8(s32 a, s32 b, s32 c, s32 d)
{
    u32 keep = 1;
    s32 x = *(s16 *)&gUnk_030012A0;
    s32 y = *(s16 *)&gUnk_03001710;
    u32 r = 1;
    s32 k = 0x80;
    s32 w = 0x140;
    s32 ud = ((u32)d << 17) >> 16;
    s32 ua = ((u32)a << 17) >> 16;
    s32 ub = ((u32)b << 17) >> 16;
    s32 sc = (c << 17) >> 16;
    s32 v;

    if (sc < x + 0x60) {
        gUnk_030012A0--;
        sub_08033440();
        r = 0;
    } else if (sc > x + w) {
        gUnk_030012A0++;
        sub_08033440();
        r = 0;
    } else {
        v = (s16)ua;
        if (v < x + 0x60) {
            scrollX(v - (gUnk_030012A0 + 0xA0));
            r = 0;
        } else if (v > x + w) {
            scrollX(v - (gUnk_030012A0 + w));
            r = 0;
        }
    }
    {
        s32 yy = *(s16 *)&gUnk_03001710;
        s32 yhi, ylo, t;
        yhi = yy + w;
        yhi -= k;
        yhi -= 0x3C;
        t = (s16)ud;
        ylo = yy + k;
        if (t < ylo) {
            gUnk_03001710 -= 4;
            sub_08033440();
            r = 0;
        } else if (t > yhi) {
            gUnk_03001710 += 4;
            sub_08033440();
            r = 0;
        } else {
            v = (s16)ub;
            if (v < ylo) {
                scrollY(v - (gUnk_03001710 + k));
                r = 0;
            } else if (v > yhi) {
                scrollY(v - yhi);
                keep = 0;
                r = 0;
            }
        }
    }
    if (keep == 0 || (x == *(s16 *)&gUnk_030012A0 && y == *(s16 *)&gUnk_03001710))
        gUnk_03001A1C |= 0x80000;
    return r;
}
