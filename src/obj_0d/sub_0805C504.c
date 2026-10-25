#include "player.h"

extern u8 gUnk_030004E9;
extern u8 gUnk_086622A8[];

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_08071E14(u32 a);
void sub_080720AC(void);
void sub_0807204C(u32 a, u32 b, u32 c);
s32 sub_08072144(void);

void sub_0805C504(struct Player *o)
{
    s32 y;
    s32 k;

    if (o->x04 == 0xF) {
        if (!(o->x0C & 1))
            return;
        sub_08071E14(0x12);
        sub_0804A644(o, 0x10, o->x40, gUnk_030004E9, gUnk_086622A8);
        o->x += -0x1000;
        y = o->y;
        k = 0x2000;
        o->y = y + k;
    } else {
        if (o->x04 == 0x10) {
            if (!(o->x0C & 1))
                return;
            sub_0804A644(o, 0x11, o->x40, gUnk_030004E9, gUnk_086622A8);
            return;
        }
        if (o->x04 == 0x11) {
            if (o->x54 == 8)
                sub_08071990(0x5F, 8, 0x10, 0x40, 0, 0x80, 0);
            if (!(o->x0C & 1))
                return;
            sub_080720AC();
            sub_0807204C(0x16, 0x80, 0);
            sub_0804A644(o, 0x12, o->x40, gUnk_030004E9, gUnk_086622A8);
            y = o->y;
            k = -0x2000;
            o->y = y + k;
        } else {
            if (!(o->x0C & 1))
                return;
            if (sub_08072144() != 0)
                sub_080720AC();
            sub_08071990(0x94, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_0804A644(o, 0x13, o->x40, gUnk_030004E9, gUnk_086622A8);
            return;
        }
    }
}
