#include "player.h"

struct Action {
    u8 pad_00[0x7];
    u8 x07;  /* input bits tested against gUnk_03001990 */
    u8 pad_08[0x4];
    s16 x0C;
    u8 pad_0E[0xE];
    u32 x1C;
};

extern u16 gUnk_03001A3C;
extern u8 gUnk_030019A4;
extern u8 gUnk_03001990;
extern u8 gUnk_030019F4;

u8 sub_08048DA0(struct Player *p, struct Action *a)
{
    if (a->x0C <= gUnk_03001A3C) {
        gUnk_030019A4 = 0;
        if (a->x1C & 2) {
            if (!(gUnk_030019F4 & a->x07))
                return 1;
        } else if (a->x1C & 4) {
            if (gUnk_03001990 & a->x07)
                return 1;
        } else if (gUnk_03001990 == a->x07) {
            return 1;
        }
    }
    return 0;
}
