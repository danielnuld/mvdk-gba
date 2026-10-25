#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern u16 gUnk_030003A8;

void sub_080532C0(struct Player *p)
{
    sub_0804A644(p, 0x39, p->x40, gUnk_030003AD, gUnk_080B77F4);
    p->x -= 0x800;
    p->y -= 0x800;
    gUnk_03001A1C |= 0x02010000;
    gUnk_030019A0 |= 0x20000000;
    p->x0F = 0;
    gUnk_030003A8 = 0;
    gUnk_03001A1C |= 0x4000000;
}
