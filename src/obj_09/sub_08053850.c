#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);

extern u32 gUnk_030019A0;

void sub_08053850(struct Player *p)
{
    if (p->x0C & 1) {
        gUnk_030019A0 |= 0x4000;
        sub_0804A644(p, 0x32, p->x40, gUnk_030003AD, gUnk_080B77F4);
        if (p->x40 == 0)
            p->x += 0xC00;
        else
            p->x -= 0xC00;
    }
}
