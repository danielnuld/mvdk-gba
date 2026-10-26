#include "obj18.h"

u8 sub_08064574(struct Player *o);
void sub_08064894(u32 a);

void sub_08064164(struct Player *o)
{
    u16 v;

    if (sub_08064574(o) == 0) {
        if (o->x54 == 0x2C) {
            v = o->x54;
            if (o->x04 == 5) {
                if (gUnk_0300196C != 2)
                    sub_08064894(2);
            } else if (o->x04 == 7) {
                if (gUnk_0300196C != 3)
                    sub_08064894(3);
            } else if (o->x04 == 6) {
                if (gUnk_0300196C != 1)
                    sub_08064894(1);
            }
            o->x54 = v;
        } else if (o->x0C & 1) {
            sub_0804A748(&gUnk_030006E0->act[0], o, 4, o->x40, gUnk_030006E0->x11, gUnk_086641E8);
        }
    }
}
