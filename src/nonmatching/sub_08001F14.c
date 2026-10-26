/* NONMATCHING: registers only (tile value t kept in r1 with t-1 in r0; base+index operand order) */
#include "global.h"

u16 *sub_08002390(s32 *point, s32 *tile, s32 *index);

struct V {
    s32 x, y;
};

struct S4 {
    u32 x;
};

struct Rec {
    u8 pad[0xC];
    u16 id;
};

struct Map {
    s32 head;
    u8 pad[0x6008];
    u16 tiles[0x1000];
};

struct State {
    u8 pad[0x348];
    u32 a;
    u32 b;
};

extern struct Map *gUnk_0807820C;
extern struct State *gUnk_03000924;

u32 sub_08001F14(s32 *pos)
{
    struct V point;
    s32 tile[2];
    u16 *found;
    u16 t;
    s32 f;

    point = *(struct V *)pos;
    point.x <<= 3;
    point.y <<= 3;
    found = sub_08002390((s32 *)&point, tile, 0);
    if (found != NULL) {
        s32 base;

        tile[1] >>= 3;
        tile[0] >>= 3;
        base = (tile[1] - 1) * 0x40;
        if (base >= 0) {
            s32 j = 0;
            s32 n = *found;

            if (j < n) {
                do {
                    t = gUnk_0807820C->tiles[base + j + tile[0]];

                    if (t != 0) {
                        s32 ti = t - 1;

                        f = ((struct Rec *)((struct S4 *)gUnk_0807820C + ti))->id;

                        if (f & 0x8000) {
                            f &= 0xFFFF7FFF;
                            f--;
                            f >>= 7;
                            f &= 0xFF;
                            f++;
                            f |= 0x8000;
                            if (f == gUnk_03000924->a || f == gUnk_03000924->b)
                                return 0;
                        }
                    }
                    j++;
                } while (j < n);
            }
        }
    }
    return 1;
}
