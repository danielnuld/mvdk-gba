/* NONMATCHING: 86 -> 68. Round 9: org[2] kept, point passed through pp (r8), a block-scoped tile pointer t per inner
 * loop (r7); box[2] = right in 26 nested do-while(0), box[3] = bottom in 24 and best = 0x7FFFFFFF in 8 lift right,
 * bottom and best above the DImode org (now spilled to 0x30/0x34 like the ROM; right r5, bottom r6, best sb, out sl).
 * Remaining: the right/bottom param copies (adds r5,r2 / r6,r3) are emitted at entry instead of after the org stores,
 * sub_08002390 gets the hoisted r7 instead of a fresh sp+0x18 (also with t set after the call), and the tile[1]
 * sum lands in r1 instead of r0 (the ROM reloads org[1] into r4). A struct Box by-value parameter gave the ROM
 * entry stores but scrambled the registers (107).
 * Round 10 (no gain): loop bounds R = right; B = bottom; set after the org stores give the ROM's late adds r5,r2 /
 * r6,r3 copies but org then gets r5/r6 instead of being spilled (74; R/B do-while grids 79-127, greedy 74); the
 * sub_08002390 call through a static inline wrapper; exit-block forms (tile[1], out[], t[0], volatile reads: 68-105). */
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
    s32 *pp;
    s32 *o = out;
    s32 d;
    u16 *found;

    do { do { do { do { do { do { do { do { best = 0x7FFFFFFF; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    box[0] = x;
    box[1] = y;
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { box[2] = right; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { box[3] = bottom; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    org[0] = x;
    org[1] = y;
    pp = point;
    for (pp[1] = y; pp[1] < bottom; pp[1] += 8) {
        for (point[0] = org[0]; point[0] < right; point[0] += 8) {
            s32 *t = tile;

            found = sub_08002390(pp, tile, &idx);
            if (found != NULL && (((u8 *)found)[4] == 0x17 || ((u8 *)found)[4] == 9 || ((u8 *)found)[4] == 0xE)) {
                d = sub_080022AC(box, t, found, offset);
                if (d < best) {
                    s32 a = offset[0];

                    if (a < 0)
                        a = -a;
                    if (a <= 7)
                        best = d;
                }
                t[1] += *found * 8;
                if (t[1] >= org[1] && t[1] <= bottom) {
                    o[0] = tile[0];
                    o[1] = t[1] - 0xC;
                    return t[1] - org[1];
                }
            }
        }
    }
    pp[1] = bottom;
    for (point[0] = org[0]; point[0] < right; point[0] += 8) {
        s32 *t = tile;

        found = sub_08002390(pp, tile, &idx2);
        if (found != NULL && (((u8 *)found)[4] == 0x17 || ((u8 *)found)[4] == 9 || ((u8 *)found)[4] == 0xE)) {
            d = sub_080022AC(box, t, found, offset);
            if (d < best) {
                s32 a = offset[0];

                if (a < 0)
                    a = -a;
                if (a <= 7)
                    best = d;
            }
            t[1] += *found * 8;
            if (t[1] >= org[1] && t[1] <= bottom) {
                o[0] = tile[0];
                o[1] = t[1] - 0xC;
                return t[1] - org[1];
            }
        }
    }
    return -5000;
}
