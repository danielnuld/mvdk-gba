#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);

extern u32 gUnk_030019A0;

void sub_08053984(struct Player *p)
{
    if (gUnk_030019A0 & 0x8000) {
        gUnk_030019A0 |= 0x100;
        sub_0804A644(p, 0x32, p->x40, gUnk_030003AD, gUnk_080B77F4);
    }
}
