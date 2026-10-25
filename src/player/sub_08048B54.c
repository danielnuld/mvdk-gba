#include "player.h"

extern u32 gUnk_03001A1C;

void sub_0803ACFC(struct Player *p);

u8 sub_08048B54(struct Player *p)
{
    if ((s32)p->x48 > 0 && p->x02 == p->x03 - 1) {
        struct Player *o = &gPlayer[p->x48];

        o->x5C |= 0x200;
        if (o->x00 != 5)
            sub_0803ACFC(o);
        gUnk_03001A1C |= 0x40;
        return 1;
    }
    return 0;
}
