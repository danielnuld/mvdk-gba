#include "player.h"

extern u8 gUnk_030005E9;
extern u8 gUnk_08662CA4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_08071E14(u32);
void sub_080720AC(void);
void sub_0807204C(u32, u32, u32);
u32 sub_08072144(void);

void sub_0805EBEC(struct Player *o)
{
    if (o->x04 == 0xF) {
        if (!(o->x0C & 1))
            return;
        sub_08071E14(0x12);
        sub_0804A644(o, 0x10, o->x40, gUnk_030005E9, gUnk_08662CA4);
        o->x += -0x1000;
        o->y += 0x2000;
    } else if (o->x04 == 0x10) {
        if (!(o->x0C & 1))
            return;
        sub_0804A644(o, 0x11, o->x40, gUnk_030005E9, gUnk_08662CA4);
        return;
    } else if (o->x04 == 0x11) {
        if (o->x54 == 8)
            sub_08071990(0x5F, 8, 0x10, 0x40, 0, 0x80, 0);
        if (!(o->x0C & 1))
            return;
        sub_080720AC();
        sub_0807204C(0x16, 0x80, 0);
        sub_0804A644(o, 0x12, o->x40, gUnk_030005E9, gUnk_08662CA4);
        o->y += -0x2000;
    } else {
        if (!(o->x0C & 1))
            return;
        if (sub_08072144() != 0)
            sub_080720AC();
        sub_08071990(0x94, 8, 0x10, 0x40, 0, 0x80, 0);
        sub_0804A644(o, 0x13, o->x40, gUnk_030005E9, gUnk_08662CA4);
        return;
    }
}
