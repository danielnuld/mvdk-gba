#include "player.h"

extern u8 gUnk_0300196C;
extern u8 gUnk_030003C9;
extern u8 gUnk_086604B8[];

u8 sub_08057E54(struct Player *o);
void sub_08058350(u32 a);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_080579B8(struct Player *o)
{
    u16 v;

    if (sub_08057E54(o) == 0) {
        if (o->x54 == 0x2C) {
            v = o->x54;
            if (o->x04 == 5) {
                if (gUnk_0300196C != 2)
                    sub_08058350(2);
            } else if (o->x04 == 7) {
                if (gUnk_0300196C != 3)
                    sub_08058350(3);
            } else if (o->x04 == 6) {
                if (gUnk_0300196C != 1)
                    sub_08058350(1);
            }
            o->x54 = v;
        } else if (o->x0C & 1) {
            sub_0804A644(o, 4, o->x40, gUnk_030003C9, gUnk_086604B8);
        }
    }
}
