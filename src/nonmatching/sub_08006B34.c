/* NONMATCHING: stack slot order only (pt/buf and ye/best swapped), adds operand order of y+h, pool placement follows (same shape as sub_0800686C) */
#include "global.h"

s32 sub_08002390();
s32 sub_080022AC();

u32 sub_08006B34(s32 x, s32 y, s32 w, s32 h, s32 *ox, s32 *oy, u8 id)
{
    s32 box[4];
    u8 buf[8];
    s32 res[2];
    s32 best = 0x7FFFFFFF;
    s32 xe, ye, tx, ty;

    *oy = 0;
    *ox = 0;
    h = y + h;
    w += x;
    x >>= 8;
    w >>= 8;
    h >>= 8;
    y >>= 8;
    box[0] = x;
    box[1] = y;
    box[2] = w;
    box[3] = h;
    w -= x;
    h -= y;
    xe = ((w + 7) & ~7) + x;
    ye = y + ((h + 7) & ~7);
    for (ty = y; ty <= ye; ty += 8) {
        for (tx = x; tx <= xe; tx += 8) {
            s32 pt[2];
            u8 *o;
            s32 d;
            pt[0] = tx;
            pt[1] = ty;
            o = (u8 *)sub_08002390(pt, buf, 0);
            if (o != 0 && o[4] == 3 && (o[0xf] == 0 || o[0xf] == id)
                && (d = sub_080022AC(box, buf, o, res)) < best) {
                s32 a = res[0];
                if (a < 0)
                    a = -a;
                if (a < 8) {
                    best = d;
                    *ox = res[0];
                    *oy = res[1];
                }
            }
        }
    }
    if (best == 0x7FFFFFFF)
        return 0;
    *ox <<= 8;
    *oy <<= 8;
    return 1;
}
