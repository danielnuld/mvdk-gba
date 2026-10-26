/* NONMATCHING: branch layout and register allocation of the scroll-follow tests differ; logic matches */
#include "global.h"

extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u32 gUnk_03001A1C;

void sub_08033440(void);

void sub_08033824(s32 a, s32 b, s32 c, s32 d)
{
    u32 keep = 1;
    s32 x = *(s16 *)&gUnk_030012A0;
    s32 y = *(s16 *)&gUnk_03001710;
    u32 ud = ((u32)d << 17) >> 16;
    u32 ua = ((u32)a << 17) >> 16;
    u32 ub = ((u32)b << 17) >> 16;
    s32 sc = (c << 17) >> 16;
    s32 k = 0x80;
    s32 lo = x + 0x60;
    s32 v;

    if (sc >= lo) {
        if (sc > x + 0x140) {
            gUnk_030012A0++;
            sub_08033440();
        } else {
            v = (s16)ua;
            if (v >= lo) {
                if (v > x + 0x140) {
                    gUnk_030012A0++;
                    sub_08033440();
                }
            } else {
                gUnk_030012A0--;
                sub_08033440();
            }
        }
    } else {
        gUnk_030012A0--;
        sub_08033440();
    }
    {
        s32 yy = *(s16 *)&gUnk_03001710;
        s32 yhi = yy + 0x140 - k - 0x3C;
        s32 ylo = yy + k;
        s32 t = (s16)ud;
        if (t < ylo) {
            gUnk_03001710 -= 2;
            sub_08033440();
        } else if (t > yhi) {
            gUnk_03001710 += 2;
            sub_08033440();
        } else {
            v = (s16)ub;
            if (v < ylo) {
                gUnk_03001710 += 2;
                sub_08033440();
            } else if (v > yhi) {
                gUnk_03001710 += 2;
                sub_08033440();
                keep = 0;
            }
        }
    }
    if (keep == 0 || (x == *(s16 *)&gUnk_030012A0 && y == *(s16 *)&gUnk_03001710))
        gUnk_03001A1C |= 0x80000;
}
