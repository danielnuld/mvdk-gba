/* NONMATCHING: not matched (same family as sub_08002B04/sub_08002F14, which already differ in register allocation and
 * stack layout; this one adds two side probes at +8/-8 pixels). Written from the asm for the logic only; the second
 * pass (one row at y = bottom, same body) is not written out. */
#include "global.h"

u16 *sub_08002390(s32 *point, s32 *tile, s32 *index);
s32 sub_080022AC(s32 *box, s32 *tile, u16 *found, s32 *offset);

#define PROBE(side, probe_x)                                                                     \
    probe[0] = (probe_x);                                                                        \
    probe[1] = point[1];                                                                         \
    p = sub_08002390(probe, ptile, &pidx);                                                        \
    if (p != NULL && (((u8 *)p)[4] == 0x17 || ((u8 *)p)[4] == 9 || ((u8 *)p)[4] == 0xE)) {      \
        mode = side;                                                                             \
        d = sub_080022AC(box, ptile, p, offset);                                                 \
        if (d < bestSide) {                                                                      \
            s32 a = offset[0];                                                                   \
            if (a < 0)                                                                           \
                a = -a;                                                                          \
            if (a <= 7)                                                                          \
                bestSide = d;                                                                    \
        }                                                                                        \
    }

/* A tile probe like sub_08002B04 / sub_08002F14 for tiles of type 8, plus a probe of the tiles 8 pixels to either
 * side (types 0x17, 9, 0xE); *out gets the offset when the swept tile is hit */
s32 sub_08002C3C(s32 x, s32 y, s32 right, s32 bottom, s32 *out)
{
    s32 box[4];
    s32 point[2];
    s32 tile[2];
    s32 idx;
    s32 probe[2];
    s32 ptile[2];
    s32 pidx;
    s32 offset[2];
    s32 offset2[2];
    s32 idx2;
    s32 ox, oy;
    s32 bestSide = 0x7FFFFFFF;
    s32 best = 0x7FFFFFFF;
    s32 mode = 0;
    s32 d, d2;
    u16 *found;
    u16 *p;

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
                PROBE(2, point[0] + 8)
                probe[0] -= 0x10;
                p = sub_08002390(probe, ptile, &pidx);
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
                if (tile[1] >= oy && tile[1] <= bottom) {
                    out[0] = mode != 0 ? offset2[0] : 0;
                    out[1] = tile[1] - 0xC;
                    return d2 < bestSide ? tile[1] - oy - 6 : -5000;
                }
            }
        }
    }
    return -5000;
}
