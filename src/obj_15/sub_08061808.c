#include "player.h"

extern u8 gUnk_0300068D;
extern u8 gUnk_086637A0[];

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_08061808(struct Player *o)
{
    if (o->x04 == 0xD) {
        if (o->x0C & 1) {
            sub_0804A644(o, 0xE, o->x40, gUnk_0300068D, gUnk_086637A0);
            o->x += -0x1000;
            o->y += 0x2000;
        }
    } else {
        if (o->x54 == 0x3C)
            sub_08071990(0x8E, 8, 0x10, 0x40, 0, 0x80, 0);
        if (o->x0C & 1) {
            sub_0804A644(o, 4, o->x40, gUnk_0300068D, gUnk_086637A0);
            o->x4C = -1;
            o->x5C &= 0xFFFFFF00;
        }
    }
}
