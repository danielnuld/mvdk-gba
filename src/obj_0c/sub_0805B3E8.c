#include "player.h"

extern u8 gUnk_0300042F;
extern u8 gUnk_08660EA8[];
extern u8 gUnk_03000434;
extern u8 gUnk_03000432;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0805B3E8(struct Player *o)
{
    if (o->x04 == 0xC) {
        if (o->x0C & 1) {
            sub_0804A644(o, 0xD, o->x40, gUnk_0300042F, gUnk_08660EA8);
            o->x += -0x1000;
            o->y += 0x2000;
        }
    } else if (gUnk_03000434 == 2) {
        sub_0804A644(o, 0xE, o->x40, gUnk_0300042F, gUnk_08660EA8);
        if (gUnk_03000432)
            gUnk_03000434 = 3;
        else
            gUnk_03000434 = 4;
        o->x5C = 0x100000;
    }
}
