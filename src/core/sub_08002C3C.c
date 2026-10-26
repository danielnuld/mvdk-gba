#include "global.h"

struct Pt {
    s32 x;
    s32 y;
};

u16 *sub_08002390(struct Pt *point, s32 *tile, s32 *index);
s32 sub_080022AC(s32 *box, s32 *tile, u16 *found, s32 *offset);

s32 sub_08002C3C(s32 x, s32 y, s32 right, s32 bottom, s32 *out)
{
    s32 box[4];
    struct Pt point;
    s32 tile[2];
    s32 idx;
    struct Pt probe;
    s32 ptile[2];
    s32 pidx;
    s32 offset[2];
    s32 offset2[2];
    s32 idx2;
    s32 pidx2;
    struct Pt o;
    struct Pt e;
    s32 best;
    s32 bestSide;
    s32 mode;
    s32 d, d2, d3;
    u16 *found;
    u16 *p;

    best = bestSide = 0x7FFFFFFF;
    mode = 0;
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
                probe = point;
                probe.x += 8;
                p = sub_08002390(&probe, ptile, &pidx);
                if (p != NULL && (((u8 *)p)[4] == 0x17 || ((u8 *)p)[4] == 9 || ((u8 *)p)[4] == 0xE)) {
                    mode = 2;
                    d = sub_080022AC(box, ptile, p, offset);
                    if (d < bestSide) {
                        s32 a = offset[0];
                        if (a < 0)
                            a = -a;
                        if (a <= 7)
                            bestSide = d;
                    }
                }
                probe.x -= 0x10;
                p = sub_08002390(&probe, ptile, &pidx);
                if (p != NULL && (((u8 *)p)[4] == 0x17 || ((u8 *)p)[4] == 9 || ((u8 *)p)[4] == 0xE)) {
                    mode = 1;
                    d = sub_080022AC(box, ptile, p, offset);
                    if (d < bestSide) {
                        s32 a = offset[0];
                        if (a < 0)
                            a = -a;
                        if (a <= 7)
                            bestSide = d;
                    }
                }
                d2 = sub_080022AC(box, tile, found, offset2);
                if (d2 < best) {
                    s32 a = offset2[0];
                    if (a < 0)
                        a = -a;
                    if (a <= 7)
                        best = d2;
                }
                tile[1] += *found * 8;
                if (tile[1] >= o.y && tile[1] <= e.y) {
                    if (mode != 0)
                        out[0] = offset2[0];
                    else
                        out[0] = 0;
                    out[1] = tile[1] - 0xC;
                    if (d2 < bestSide)
                        return tile[1] - o.y - 6;
                    return -5000;
                }
            }
        }
    }
    point.y = e.y;
    for (point.x = o.x; point.x < e.x; point.x += 8) {
        found = sub_08002390(&point, tile, &idx2);
        if (found != NULL && ((u8 *)found)[4] == 8) {
            probe = point;
            probe.x += 8;
            p = sub_08002390(&probe, ptile, &pidx2);
            if (p != NULL && (((u8 *)p)[4] == 0x17 || ((u8 *)p)[4] == 9 || ((u8 *)p)[4] == 0xE)) {
                mode = 2;
                d = sub_080022AC(box, ptile, p, offset);
                if (d < bestSide) {
                    s32 a = offset[0];
                    if (a < 0)
                        a = -a;
                    if (a <= 7)
                        bestSide = d;
                }
            }
            probe.x -= 0x10;
            p = sub_08002390(&probe, ptile, &pidx2);
            if (p != NULL && (((u8 *)p)[4] == 0x17 || ((u8 *)p)[4] == 9 || ((u8 *)p)[4] == 0xE)) {
                mode = 1;
                d = sub_080022AC(box, ptile, p, offset);
                if (d < bestSide) {
                    s32 a = offset[0];
                    if (a < 0)
                        a = -a;
                    if (a <= 7)
                        bestSide = d3;
                }
            }
            d3 = sub_080022AC(box, tile, found, offset2);
            if (d3 < best) {
                s32 a = offset2[0];
                if (a < 0)
                    a = -a;
                if (a <= 7)
                    best = d3;
            }
            tile[1] += *found * 8;
            if (tile[1] >= o.y && tile[1] <= e.y) {
                if (mode != 0)
                    out[0] = offset2[0];
                else
                    out[0] = 0;
                out[1] = tile[1] - 0xC;
                if (d3 < bestSide)
                    return tile[1] - o.y - 6;
                return -5000;
            }
        }
    }
    return -5000;
}
