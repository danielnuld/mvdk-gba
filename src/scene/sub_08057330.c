#include "player.h"

struct Unk08057330 {
    u8 pad_000[0x100];
    u8 x100;
    u8 pad_101;
    u8 x102;
    u8 pad_103;
    u16 x104;
    u16 pad_106;
    s32 x108;
    s32 x10C;
};

extern s32 gUnk_03001BE8;
void sub_08034CCC(void *o, u32 a, u32 b, s32 c, u32 d);

void sub_08057330(u32 a, u32 b, u32 c, u32 d, struct Unk08057330 *o)
{
    u32 x = o->x100;
    u32 y = o->x102;
    s32 v;
    if (gUnk_03001BE8 >= o->x108 && gUnk_03001BE8 <= o->x10C) {
        if (o->x104)
            v = ((gUnk_03001BE8 - o->x108) * o->x104) >> 8;
        else
            v = -1;
        sub_08034CCC(o, x, y, v, 7);
    }
}
