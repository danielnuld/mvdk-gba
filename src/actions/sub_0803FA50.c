#include "player.h"

extern struct Player *gUnk_030019AC;
extern u8 gUnk_03001B68;
extern u8 gUnk_03001B74;
extern u8 gUnk_03001B5C;
extern u8 gUnk_03001B64;
extern u8 gUnk_03001B50;
extern u32 gUnk_030019A0;

s8 sub_0803F9A8(struct Player *, s16, s16);

/* moves gUnk_030019AC by dx (8.8) if sub_0803F9A8 lets it (its OAM x follows); blocked: clears the five link
 * globals and sets gUnk_030019A0 bit 0x200 (pushed right) or 0x400 (left) */
void sub_0803FA50(struct Player *p, s16 dx)
{
    s32 dy = p->y - gUnk_030019AC->y;

    if (sub_0803F9A8(gUnk_030019AC, dx, dy)) {
        gUnk_030019AC->x += dx;
        gUnk_030019AC->oam.x += (u16)(dx >> 8);
    } else {
        gUnk_03001B68 = 0;
        gUnk_03001B74 = 0;
        gUnk_03001B5C = 0;
        gUnk_03001B64 = 0;
        gUnk_03001B50 = 0;
        if (dx > 0)
            gUnk_030019A0 |= 0x200;
        else
            gUnk_030019A0 |= 0x400;
    }
}
