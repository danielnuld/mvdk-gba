#include "player.h"

extern u16 gUnk_030005DE;
extern u8 gUnk_03000680[];
extern u8 gUnk_08663488[];
extern u8 gUnk_08663568[];
extern u8 gUnk_08663648[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_0805FF68(struct Player *);
void sub_0805F408(struct Player *);
void sub_0805F5EC(struct Player *);
void sub_0805F7D0(struct Player *);

void sub_0805F9B4(struct Player *o)
{
    sub_0805FF68(o);
    if (o->x00 == 0xB1) {
        sub_0805F408(o);
        if (gUnk_030005DE != 0) {
            if ((u16)o->x04 <= 1)
                sub_0804A644(o, 2, o->x40, gUnk_03000680[0], gUnk_08663488);
        } else if ((u16)(o->x04 - 2) <= 1)
                sub_0804A644(o, 0, o->x40, gUnk_03000680[0], gUnk_08663488);
    } else if (o->x00 == 0xB3) {
        sub_0805F5EC(o);
        if (gUnk_030005DE != 0) {
            if ((u16)o->x04 <= 1)
                sub_0804A644(o, 2, o->x40, gUnk_03000680[1], gUnk_08663568);
        } else if ((u16)(o->x04 - 2) <= 1)
                sub_0804A644(o, 0, o->x40, gUnk_03000680[1], gUnk_08663568);
    } else if (o->x00 == 0xB5) {
        sub_0805F7D0(o);
        if (gUnk_030005DE != 0) {
            if ((u16)o->x04 <= 1)
                sub_0804A644(o, 2, o->x40, gUnk_03000680[2], gUnk_08663648);
        } else if ((u16)(o->x04 - 2) <= 1)
                sub_0804A644(o, 0, o->x40, gUnk_03000680[2], gUnk_08663648);
    }
}
