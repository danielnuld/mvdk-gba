#include "player.h"

struct Unk03000368 {
    s32 x00;
    s32 x04;
};

struct ActionList {
    u8 x00;
    u8 x01;
};

extern struct Unk03000368 gUnk_03000368;
extern u8 gUnk_03000386;
extern u8 gUnk_080B5F80[];

void sub_0802BC64(u8, u32);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0804C35C(struct Player *p)
{
    if (p->x35) {
        s32 d;
        sub_0802BC64(p->x35 - 1, 2);
        p->x35 = 0;
        p->x5C &= 0xFFFFFF00;
        p->x5C &= 0xFF7FFFFF;
        d = p->x + (((struct ActionList *)p->x84)->x01 << 7) - gUnk_03000368.x00;
        if (d - 0x800 >= 0 ? d - 0x800 > 0x7FF : 0x800 - d > 0x7FF)
            sub_0804A644(p, 0x1B, p->x40, gUnk_03000386, gUnk_080B5F80);
        else
            sub_0804A644(p, 0x1C, p->x40, gUnk_03000386, gUnk_080B5F80);
        sub_080410B4(p->x3D, 0x45, 0);
    } else if (((p->x5C & 0xF0) >> 4) & 4) {
        p->x5C &= 0xFFFFFF00;
        p->x5C &= 0xFF7FFFFF;
        if (gUnk_03000368.x04 < p->y)
            sub_0804A644(p, 2, p->x40, gUnk_03000386, gUnk_080B5F80);
        else
            sub_0804A644(p, 3, p->x40, gUnk_03000386, gUnk_080B5F80);
    }
}
