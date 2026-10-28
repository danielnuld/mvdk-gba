#include "global.h"

u8 *sub_08002390();
u32 sub_080067F0(s32 x0, s32 y0, s32 x1_, s32 y1_)
{
    s32 pt[2]; s32 a[2]; s32 b; s32 c; u8 *o;
    s32 y; s32 yc; s32 x1, y1;
    asm("" : "=r"(yc) : "0"(y0));
    asm("" : "=r"(x1) : "0"(x1_));
    asm("" : "=r"(y1) : "0"(y1_));
    asm("" :: "r"(x1_), "r"(y1_));
    for (pt[1] = y = y0; y < y1; y = (pt[1] += 8)) {
        asm("" :: "r"(y1));
        for (pt[0] = x0; pt[0] < x1; pt[0] += 8) {
            o = sub_08002390(pt, a, &b);
            if (o == 0 || o[4] != 8) return 0;
        }
    }
    pt[1] = y = y1;
    for (pt[0] = x0; pt[0] < x1; pt[0] += 8) {
        o = sub_08002390(pt, a, &c);
        if (o == 0 || o[4] != 8) return 0;
    }
    asm("" :: "r"(x0)); asm("" :: "r"(yc)); asm("" :: "r"(yc)); asm("" :: "r"(yc)); asm("" :: "r"(yc)); asm("" :: "r"(yc)); asm("" :: "r"(y1)); asm("" :: "r"(y1));
    return 1;
}
