#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);

extern u32 gUnk_030019A0;
extern u32 gUnk_03001A1C;

void sub_08071990(u32, u32, u32, u32, u32, u32, u32);

void sub_080538B4(struct Player *p)
{
    if (gUnk_030019A0 & 0x800) {
        gUnk_03001A1C |= 0x800000;
        sub_0804A644(p, 0x2D, p->x40, gUnk_030003AD, gUnk_080B77F4);
        sub_08071990(0xA2, 8, 0x10, 0x40, 0, 0x80, 0);
    }
}
