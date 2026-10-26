/* NONMATCHING: same logic, different register allocation (x in r8 in the ROM). Not built: the ROM keeps the
 * function's assembly until this matches (tools/check.py sub_0800686C src/nonmatching/tilesearch.c). */
#include "global.h"

u8 *sub_08002390(s32 *point, u8 *tile, u32);
s32 sub_080022AC(s32 *box, u8 *tile, u8 *found, s32 *offset);

/* The tile of type 0x12 (and of `kind`, or of none) nearest to the box (x, y) .. (x + w, y + h) (8.8 fixed point),
 * searched every 8 pixels over the box, among those less than 8 pixels away horizontally: its offset into *dx, *dy
 * (8.8); 1 if there is one */
u32 sub_0800686C(s32 x, s32 y, s32 w, s32 h, s32 *dx, s32 *dy, u8 kind)
{
    s32 box[4];
    u8 tile[8];
    s32 point[2];
    s32 offset[2];
    u8 k;
    s32 tx, ty, right, bottom;
    s32 best;
    u8 *found;
    s32 d;

    k = kind;
    best = 0x7FFFFFFF;
    *dy = 0;
    *dx = 0;
    bottom = y + h;
    right = x + w;
    x >>= 8;
    right >>= 8;
    bottom >>= 8;
    y >>= 8;
    box[0] = x;
    box[1] = y;
    box[2] = right;
    box[3] = bottom;
    right -= x;  /* now the last column and row searched: the box rounded up to 8 pixels */
    bottom -= y;
    right = ((right + 7) & -8) + x;
    bottom = ((bottom + 7) & -8) + y;
    for (ty = y; ty <= bottom; ty += 8) {
        for (tx = x; tx <= right; tx += 8) {
            point[0] = tx;
            point[1] = ty;
            found = sub_08002390(point, tile, 0);
            if (found != NULL && found[4] == 0x12 && (found[0xF] == 0 || found[0xF] == k)) {
                d = sub_080022AC(box, tile, found, offset);
                if (d < best) {
                    s32 a = offset[0];
                    if (a < 0)
                        a = -a;
                    if (a <= 7) {
                        best = d;
                        *dx = offset[0];
                        *dy = offset[1];
                    }
                }
            }
        }
    }
    if (best == 0x7FFFFFFF)
        return 0;
    *dx <<= 8;
    *dy <<= 8;
    return 1;
}
