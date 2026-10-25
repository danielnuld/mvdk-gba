#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);

extern struct Player *gUnk_03001998;
extern u32 gUnk_030019A0;

void sub_08053918(struct Player *p)
{
    s32 d = ((p->x >> 8) + (((u8 *)p->x84)[1] >> 1))
          - ((gUnk_03001998->x >> 8) + (((u8 *)gUnk_03001998->x84)[1] >> 1));

    if (d < 0)
        d = -d;
    if (d > 0xC) {
        gUnk_030019A0 |= 0x4000;
        sub_0804A644(p, 0x30, p->x40, gUnk_030003AD, gUnk_080B77F4);
    }
}
