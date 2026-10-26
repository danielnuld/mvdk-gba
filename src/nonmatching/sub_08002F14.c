/* NONMATCHING: register allocation/stack layout (same family as sub_08002B04: point/tile addresses in sb/r7+r8, best in sl, x,y spilled) */
#include "global.h"

u16 *sub_08002390(s32 *point, s32 *tile, s32 *index);
s32 sub_080022AC(s32 *box, s32 *tile, u16 *found, s32 *offset);

s32 sub_08002F14(s32 x, s32 y, s32 right, s32 bottom, s32 *out)
{
    s32 box[4];
    s32 point[2];
    s32 tile[2];
    s32 idx;
    s32 offset[2];
    s32 idx2;
    s32 ox, oy;
    s32 best;
    s32 d;
    u16 *found;

    best = 0x7FFFFFFF;
    box[0] = x;
    box[1] = y;
    box[2] = right;
    box[3] = bottom;
    ox = x;
    oy = y;
    point[1] = y;
    for (; point[1] < bottom; point[1] += 8) {
        for (point[0] = ox; point[0] < right; point[0] += 8) {
            found = sub_08002390(point, tile, &idx);
            if (found != NULL && ((u8 *)found)[4] == 8) {
                d = sub_080022AC(box, tile, found, offset);
                if (d < best) {
                    s32 a = offset[0];

                    if (a < 0)
                        a = -a;
                    if (a <= 7)
                        best = d;
                }
                tile[1] += *found * 8;
                if (tile[1] >= oy && tile[1] <= bottom) {
                    out[0] = tile[0];
                    out[1] = tile[1] - 0xC;
                    return tile[1] - oy - 6;
                }
            }
        }
    }
    point[1] = bottom;
    for (point[0] = ox; point[0] < right; point[0] += 8) {
        found = sub_08002390(point, tile, &idx2);
        if (found != NULL && ((u8 *)found)[4] == 8) {
            d = sub_080022AC(box, tile, found, offset);
            if (d < best) {
                s32 a = offset[0];

                if (a < 0)
                    a = -a;
                if (a <= 7)
                    best = d;
            }
            tile[1] += *found * 8;
            if (tile[1] >= oy && tile[1] <= bottom) {
                out[0] = tile[0];
                out[1] = tile[1] - 0xC;
                return tile[1] - oy - 6;
            }
        }
    }
    return -5000;
}
