/* NONMATCHING: registers only (r0..r3 allocation of the gUnk_030005EA/EC update; ROM has an adds r3,r0 copy) */
#include "player.h"

extern u8 gUnk_030005E9;
extern u8 gUnk_08662CA4[];
extern u16 gUnk_030005EC;
extern s16 gUnk_030005EA;
extern u16 gUnk_030005E0;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0805F0FC(struct Player *);

void sub_0805EB24(struct Player *o)
{
    s16 *q;

    if (o->x04 == 0xD) {
        if (o->x0C & 1) {
            sub_0804A644(o, 0xE, o->x40, gUnk_030005E9, gUnk_08662CA4);
            o->x -= 0x1000;
            o->y += 0x2000;
        }
    } else {
        if (o->x54 == 0x3C)
            sub_08071990(0x8E, 8, 0x10, 0x40, 0, 0x80, 0);
        if (o->x0C & 1) {
            gUnk_030005EC = gUnk_030005EA;
            q = &gUnk_030005EA;
            if (*q < gUnk_030005E0 - 1)
                *q = gUnk_030005EC + 1;
            else
                *q = 0;
            sub_0805F0FC(o);
            o->x4C = -1;
            o->x5C &= 0xFFFFFF00;
        }
    }
}
