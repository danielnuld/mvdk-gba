#include "obj18.h"

u8 sub_08064574(struct Player *o);
u8 sub_080670F0(void);
void sub_0806493C(struct Player *o);

void sub_080640C0(struct Player *o)
{
    if (sub_08064574(o) == 0) {
        if (gUnk_030006E0->x2C == 0 && sub_080670F0() == 0) {
            gUnk_030006E0->x2C = gUnk_030006E0->x34;
            if (gUnk_030006E0->x30 != 0)
                sub_0804A748(&gUnk_030006E0->act[0], o, 9, 0, gUnk_030006E0->x11, gUnk_086641E8);
            else
                sub_0804A748(&gUnk_030006E0->act[0], o, 0xA, 1, gUnk_030006E0->x11, gUnk_086641E8);
        } else if (gUnk_030006E0->x2E >= gUnk_030006E0->x1C && (s8)o->x34 == 4) {
            gUnk_030006E0->x2E = 0;
            sub_0806493C(o);
        }
    }
}
