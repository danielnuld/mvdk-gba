#include "player.h"

extern u8 gUnk_030005E9;
extern u8 gUnk_08662CA4[];
extern u8 gUnk_0300196C;
extern u8 gUnk_030005CC[];

u8 sub_0805EE00(struct Player *);
void sub_0805F210(u8);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0805EA4C(struct Player *o)
{
    s16 *t;
    u16 v;

    if (sub_0805EE00(o) == 0) {
        s32 w = o->x54;
        t = &o->x54;
        if (w == 0x2C) {
            v = *t;
            if (o->x04 == 5) {
                if (gUnk_0300196C != 2) {
                    if (gUnk_030005CC[0] == 2)
                        gUnk_030005CC[0] = gUnk_0300196C;
                    else
                        gUnk_030005CC[1] = gUnk_0300196C;
                    sub_0805F210(2);
                }
            } else if (o->x04 == 7) {
                if (gUnk_0300196C != 3) {
                    if (gUnk_030005CC[0] == 3)
                        gUnk_030005CC[0] = gUnk_0300196C;
                    else
                        gUnk_030005CC[1] = gUnk_0300196C;
                    sub_0805F210(3);
                }
            } else if (o->x04 == 6) {
                if (gUnk_0300196C != 1) {
                    if (gUnk_030005CC[0] == 1)
                        gUnk_030005CC[0] = gUnk_0300196C;
                    else
                        gUnk_030005CC[1] = gUnk_0300196C;
                    sub_0805F210(1);
                }
            }
            *t = v;
        } else if (o->x0C & 1) {
            sub_0804A644(o, 4, o->x40, gUnk_030005E9, gUnk_08662CA4);
        }
    }
}
