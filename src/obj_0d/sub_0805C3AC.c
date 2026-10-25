#include "player.h"

extern u8 gUnk_0300050E;
extern u16 gUnk_03000516;
extern u8 gUnk_0300050D;
extern u8 gUnk_030004E9;
extern u8 gUnk_086622A8[];

u8 sub_0805C718(struct Player *o);
u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);
void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);

void sub_0805C3AC(struct Player *o)
{
    s16 *t;
    u16 v;
    u8 r;

    r = sub_0805C718(o);
    if (r == 0) {
        t = &o->x54;
        if (*t == 0x22) {
            sub_08038DF4(0xFF, 0xCA, 0, (o->x >> 8) + 0x20, (o->y >> 8) + 0x30, 0);
            gUnk_0300050E++;
            if (gUnk_03000516 != 0)
                gUnk_03000516 = gUnk_03000516 - 1;
            if (gUnk_0300050E == gUnk_0300050D)
                gUnk_0300050E = 0;
        } else if (o->x0C & 1) {
            v = *t;
            sub_0804A644(o, 4, o->x40, gUnk_030004E9, gUnk_086622A8);
            *t = v;
        }
    }
}
