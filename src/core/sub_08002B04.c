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
    s32 org[2];
    s32 *o;
    s32 best;
    s32 R, B;
    s32 *pp;
    u16 *found;
    s32 d;

    o = out;
    do { do { do { do { do { do { best = 0x7FFFFFFF; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    box[0] = x;
    box[1] = y;
    box[2] = right;
    box[3] = bottom;
    org[0] = x;
    org[1] = y;
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { R = right; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { B = bottom; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    point[1] = y;
    for (pp = point; pp[1] < B; pp[1] += 8) {
        do { do { do { asm("" :: "r"(pp)); } while (0); } while (0); } while (0);
        for (point[0] = org[0]; point[0] < R; point[0] += 8) {
            found = sub_08002390(pp, tile, &idx);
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
                if (tile[1] >= org[1] && tile[1] <= B) {
                    o[0] = tile[0];
                    o[1] = tile[1] - 0xC;
                    return tile[1] - org[1];
                }
            }
        }
    }
    pp[1] = B;
    for (point[0] = org[0]; point[0] < R; point[0] += 8) {
        found = sub_08002390(pp, tile, &idx2);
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
            if (tile[1] >= org[1] && tile[1] <= B) {
                o[0] = tile[0];
                o[1] = tile[1] - 0xC;
                return tile[1] - org[1];
            }
        }
    }
    return -5000;
}
