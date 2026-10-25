#include "player.h"

extern u8 gUnk_03001C90[];
extern const s32 gUnk_080B5300[];
extern u8 gUnk_03001B6C;

u8 sub_08049F6C(struct Player *p)
{
    if (gUnk_03001C90[p->x3D]) {
        gUnk_03001C90[p->x3D] = 0;
        p->y = gUnk_080B5300[gUnk_03001B6C];
        p->x = p->x10;
        if (++gUnk_03001B6C > 9)
            gUnk_03001B6C = 0;
        return 1;
    }
    return 0;
}
