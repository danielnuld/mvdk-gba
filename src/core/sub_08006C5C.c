#include "global.h"

struct BG { u8 pad[0x400C]; u16 map[32][64]; };
extern struct BG *gUnk_0807820C;

void sub_08006C5C(s32 x, s32 y0, s32 x2, s32 y2, u32 val)
{
    s32 y, i;

    for (y = y0; y <= y0; y++) {
        for (i = x; i < x2; i++)
            gUnk_0807820C->map[y][i] = val;
    }
    if (val > 4)
        val = 0xe;
    for (; y < y2; y++) {
        i = x;
        if (i < x2) {
            do {
                gUnk_0807820C->map[y][i] = val;
            } while (++i < x2);
        }
    }
}
