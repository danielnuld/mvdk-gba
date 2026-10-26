#include "player.h"

struct Unk34 {
    u8 pad_00[0x34];
    s8 x34;
};

extern struct Unk34 *gUnk_03001D38;
extern struct Unk34 *gUnk_030019AC;
extern u32 gUnk_03001A1C;

u32 sub_080610F0(struct Player *o)
{
    if (gUnk_03001D38->x34 != 0 && gUnk_030019AC->x34 != 0 && (gUnk_03001A1C & 0x2000))
        ((void (*)(struct Player *))(*(u32 **)&o->xA0)[0x34 / 4])(o);
    return;
}
