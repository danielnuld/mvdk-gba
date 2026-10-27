#include "global.h"

struct Pt {
    s32 x;
    s32 y;
};

u16 *sub_08002390(struct Pt *point, s32 *tile, s32 *index);
s32 sub_080022AC(s32 *box, s32 *tile, u16 *found, s32 *offset);

s32 sub_08002F14(s32 x, s32 y, s32 right, s32 bottom, s32 *out)
{
    s32 box[4];
    struct Pt point;
    s32 tile[2];
    s32 idx;
    s32 offset[2];
    s32 idx2;
    struct Pt o;
    struct Pt e;
    s32 best;
    s32 d;
    u16 *found;

    best = 0x7FFFFFFF;
    box[0] = x;
    box[1] = y;
    box[2] = right;
    box[3] = bottom;
    o.x = x;
    o.y = y;
    e.x = right;
    e.y = bottom;
    for (point.y = o.y; point.y < e.y; point.y += 8) {
        for (point.x = o.x; point.x < e.x; point.x += 8) {
            found = sub_08002390(&point, tile, &idx);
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
                if (tile[1] >= o.y && tile[1] <= e.y) {
                    out[0] = tile[0];
                    out[1] = tile[1] - 0xC;
                    return tile[1] - o.y - 6;
                }
            }
        }
    }
    point.y = e.y;
    for (point.x = o.x; point.x < e.x; point.x += 8) {
        found = sub_08002390(&point, tile, &idx2);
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
            if (tile[1] >= o.y && tile[1] <= e.y) {
                out[0] = tile[0];
                out[1] = tile[1] - 0xC;
                return tile[1] - o.y - 6;
            }
        }
    }
    return -5000;
}
