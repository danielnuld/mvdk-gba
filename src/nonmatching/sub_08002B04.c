/* NONMATCHING: register priority. The 0x30/0x34 slots are reload spill slots of the x,y params (an org[2] copy is kept in a DImode register, so drop it and use x,y). ROM: right r5, bottom r6, &point in r8, best sb, out sl, x/y spilled; ours spills best instead. Two idx slots (0x20, 0x2C) suggest the probe is a static inline with its own idx local. agent5: with org[2] kept, global alloc gives the DImode org (20 refs/139, size 2) top priority so it takes r5:r6; the ROM must rank it below right/bottom (then no lo pair is left and it spills to 0x30/0x34). An address-taken org (s32 *op = org) lands at sp+0x10 whatever the declaration order Round 7 (agent5): the ROM shape has a pointer pp = point (r8: pp[1] stores, the call arg) with point[0] direct, and a tile pointer copied inside the inner loop body (r7: tile[1] and the sub_080022AC arg, hoisted per loop; idx can live in a static inline wrapper of sub_08002390, giving the 0x20/0x2C slots). That version (x, y params, no org) is structurally closer but scores 111: x/y (8 and 14 refs) outrank right/bottom/best; with x down to 7 refs (one use replaced) x spills like the ROM, so the ROM source references x/y less. */
#include "global.h"

u16 *sub_08002390(s32 *point, s32 *tile, s32 *index);
s32 sub_080022AC(s32 *box, s32 *tile, u16 *found, s32 *offset);

s32 sub_08002B04(s32 x, s32 y, s32 right, s32 bottom, s32 *out)
{
    s32 box[4];
    s32 point[2];
    s32 tile[2];
    s32 idx;
    s32 offset[2];
    s32 idx2;
    s32 best;
    s32 org[2];
    s32 *o = out;
    s32 d;
    u16 *found;

    best = 0x7FFFFFFF;
    org[0] = x;
    org[1] = y;
    box[0] = x;
    box[1] = y;
    box[2] = right;
    box[3] = bottom;
    point[1] = y;
    for (; point[1] < bottom; point[1] += 8) {
        for (point[0] = org[0]; point[0] < right; point[0] += 8) {
            found = sub_08002390(point, tile, &idx);
            if (found != NULL && (((u8 *)found)[4] == 0x17 || ((u8 *)found)[4] == 9 || ((u8 *)found)[4] == 0xE)) {
                d = sub_080022AC(box, tile, found, offset);
                if (d < best) {
                    s32 a = offset[0];

                    if (a < 0)
                        a = -a;
                    if (a <= 7)
                        best = d;
                }
                tile[1] += *found * 8;
                if (tile[1] >= org[1] && tile[1] <= bottom) {
                    o[0] = tile[0];
                    o[1] = tile[1] - 0xC;
                    return tile[1] - org[1];
                }
            }
        }
    }
    point[1] = bottom;
    for (point[0] = org[0]; point[0] < right; point[0] += 8) {
        found = sub_08002390(point, tile, &idx2);
        if (found != NULL && (((u8 *)found)[4] == 0x17 || ((u8 *)found)[4] == 9 || ((u8 *)found)[4] == 0xE)) {
            d = sub_080022AC(box, tile, found, offset);
            if (d < best) {
                s32 a = offset[0];

                if (a < 0)
                    a = -a;
                if (a <= 7)
                    best = d;
            }
            tile[1] += *found * 8;
            if (tile[1] >= org[1] && tile[1] <= bottom) {
                o[0] = tile[0];
                o[1] = tile[1] - 0xC;
                return tile[1] - org[1];
            }
        }
    }
    return -5000;
}
