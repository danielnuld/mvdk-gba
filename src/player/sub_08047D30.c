#include "player.h"

struct Action {
    u8 pad_00[0xC];
    s16 x0C;
};

extern u8 gUnk_030019A4;
extern u16 gUnk_03001984;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern u8 gUnk_03001990;

u8 sub_08047D30(struct Player *p, struct Action *a)
{
    gUnk_030019A4 = 0;
    if (gUnk_03001984 < a->x0C && (gUnk_03001A1C & 0x80000) && !(gUnk_030019A0 & 0x20000000))
        return 0;
    if (gUnk_03001990)
        return 0;
    return 1;
}
