#include "player.h"

extern u8 gUnk_030003C9;
extern u8 gUnk_086604B8[];
extern s16 gUnk_030003DC;
extern s16 gUnk_030003DA;
extern u16 gUnk_030003C0;

void sub_0805824C(struct Player *o);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_08057B78(struct Player *o)
{
    if (o->x04 == 0xE) {
        if (o->x0C & 1) {
            sub_0804A644(o, 0xF, o->x40, gUnk_030003C9, gUnk_086604B8);
            o->x += -0x1000;
            o->y += 0x2000;
        }
    } else {
        if (o->x54 == 0x3C)
            sub_08071990(0x8E, 8, 0x10, 0x40, 0, 0x80, 0);
        if (o->x0C & 1) {
            gUnk_030003DC = gUnk_030003DA;
            gUnk_030003DA = gUnk_030003DA < gUnk_030003C0 - 1 ? gUnk_030003DA + 1 : 0;
            sub_0805824C(o);
            o->x4C = -1;
            o->x5C &= 0xFFFFFF00;
        }
    }
}
