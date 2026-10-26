/* NONMATCHING: the scrolls are static inline helpers taking an s16 delta (keeps the lsls/asrs and the ldrh reuse of the ROM). Left: register allocation (ROM spills x to [sp,#8] and keeps ua in ip; constants 0x140/k rematerialized; yhi built as yy + 0x140 - k then - 0x3C) */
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
    s32 ud = ((u32)d << 17) >> 16;
    s32 ua = ((u32)a << 17) >> 16;
    s32 ub = ((u32)b << 17) >> 16;
    s32 sc = (c << 17) >> 16;
    s32 v;

    if (sc < x + 0x60) {
        gUnk_030012A0--;
        sub_08033440();
        r = 0;
    } else if (sc > x + 0x140) {
        gUnk_030012A0++;
        sub_08033440();
        r = 0;
    } else {
        v = (s16)ua;
        if (v < x + 0x60) {
            scrollX(v - (gUnk_030012A0 + 0xA0));
            r = 0;
        } else if (v > x + 0x140) {
            scrollX(v - (gUnk_030012A0 + 0x140));
            r = 0;
        }
    }
    {
        s32 yy = *(s16 *)&gUnk_03001710;
        s32 yhi = yy + 0x140 - k - 0x3C;
        s32 ylo = yy + k;
        s32 t = (s16)ud;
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
