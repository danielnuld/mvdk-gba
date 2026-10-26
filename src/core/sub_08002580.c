#include "global.h"

u8 *sub_08002390(s32 *point, s32 *tile, s32 *index);
s32 sub_080022AC(s32 *box, s32 *tile, u8 *found, s32 *offset);

u32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *dx, s32 *dy, s32 *tx, u8 limit)
{
    u32 lim = limit;
    s32 box[4];
    s32 point[2];
    s32 tile[2];
    s32 offset[2];
    s32 bottom, right;
    s32 best;
    s32 ty, tcol, next;
    u8 *found;
    s32 d, bot;

    best = 0x7FFFFFFF;
    *dy = 0;
    *dx = 0;
    bot = y + h;
    w += x;
    x >>= 8;
    w >>= 8;
    bot >>= 8;
    y >>= 8;
    box[0] = x;
    box[1] = y;
    box[2] = w;
    box[3] = bot;
    w -= x;
    bot -= y;
    right = x + ((w + 7) & -8);
    bottom = y + ((bot + 7) & -8);
    if (lim == 0) {
        lim = 0;
        for (ty = y; ty <= bottom; ty = next) {
            for (tcol = x, next = ty + 8; tcol <= right; tcol += 8) {
                point[0] = tcol;
                point[1] = ty;
                found = sub_08002390(point, tile, 0);
                if (found != NULL && (found[4] == 0xF || found[4] == 0x4D || found[4] == 0x4E)) {
                    d = sub_080022AC(box, tile, found, offset);
                    if (d < best) {
                        best = d;
                        *tx = tile[0] - 0xC;
                        *dx = offset[0];
                        *dy = offset[1];
                    }
                }
            }
        }
    } else {
        for (ty = y; ty <= bottom; ty = next) {
            for (tcol = x, next = ty + 8; tcol <= right; tcol += 8) {
                point[0] = tcol;
                point[1] = ty;
                found = sub_08002390(point, tile, 0);
                if (found != NULL && (found[4] == 0xF || found[4] == 0x4D || found[4] == 0x4E)) {
                    d = sub_080022AC(box, tile, found, offset);
                    if (d < best) {
                        s32 a = offset[0];

                        if (a < 0)
                            a = -a;
                        if (a < (s32)lim) {
                            best = d;
                            *tx = tile[0] - 0xC;
                            *dx = offset[0];
                            *dy = offset[1];
                        }
                    }
                }
            }
        }
    }
    if (best != 0x7FFFFFFF) {
        *dx <<= 8;
        *dy <<= 8;
        *tx <<= 8;
        return 1;
    }
    return 0;
}
