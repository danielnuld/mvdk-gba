/* NONMATCHING: registers only; ROM keeps top>>8 in ip plus a dead copy in r7 (r6,r4,r5 for left,right,bottom)
 * Round 7: no locals (shifts in the loop headers, 22 lines but the shifts move after the ifs), params shifted in place (30), top>>8 recomputed in the for: the ip reaching reg + dead r7 copy never appears. */
#include "player.h"

struct ActList {
    u8 pad_00[0xC];
    u32 xC;
};

struct Tile {
    u8 pad[4];
    u8 type;
};

extern struct Player *gUnk_030019AC;
extern u32 gUnk_03001938;

struct Tile *sub_08002390(s32 *a, s32 *b, s32 *c);

void sub_08003458(s32 left, s32 top, s32 right, s32 bottom)
{
    s32 xs[2];
    s32 buf1[2];
    s32 buf2;
    struct Tile *t;
    s32 l = left >> 8;
    s32 tp = top >> 8;
    s32 r = right >> 8;
    s32 b = bottom >> 8;

    if (!(((struct ActList *)gUnk_030019AC->x84)->xC & 0x1000000) && gUnk_030019AC->x32 >= 0) {
        for (xs[1] = tp; xs[1] < b; xs[1] += 8) {
            for (xs[0] = l; xs[0] < r; xs[0] += 8) {
                t = sub_08002390(xs, buf1, &buf2);
                if (t != 0) {
                    if ((u8)(t->type - 0x44) > 7) {
                        if (t->type == 0x4F) {
                            gUnk_03001938 |= 0x4000;
                            return;
                        }
                    } else {
                        switch (t->type - 0x44) {
                        case 0:
                            gUnk_03001938 |= 2;
                            return;
                        case 1:
                            gUnk_03001938 |= 4;
                            return;
                        case 2:
                            gUnk_03001938 |= 8;
                            return;
                        case 3:
                            gUnk_03001938 |= 0x10;
                            return;
                        case 4:
                            gUnk_03001938 |= 0x20;
                            return;
                        case 5:
                            gUnk_03001938 |= 0x40;
                            return;
                        case 6:
                            gUnk_03001938 |= 0x80;
                            return;
                        case 7:
                            gUnk_03001938 |= 0x1000;
                            return;
                        }
                    }
                }
            }
        }
    }
    gUnk_03001938 &= 0xFFFFAF00;
}
