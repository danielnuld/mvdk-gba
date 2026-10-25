#include "player.h"

extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;

void sub_080536EC(struct Player *p)
{
    if (p->x0C & 1) {
        if (!(gUnk_03001A1C & 0x8000))
            gUnk_03001A1C |= 0x02010800;
        gUnk_030019A0 |= 0x20000000;
    }
}
