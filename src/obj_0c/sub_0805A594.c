#include "player.h"

extern u8 gUnk_03000437;
extern u8 gUnk_03000450;
extern u16 gUnk_0300042C;
extern u8 gUnk_0300042A;
extern u16 gUnk_0300043C;
extern u8 gUnk_08660E8C[][4];
extern u8 gUnk_03000431;
extern u8 gUnk_03000436;
extern u8 gUnk_03000433;
extern u8 gUnk_0300042F;
extern u8 gUnk_08660EA8[];
extern u16 gUnk_0300043E;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0805A594(struct Player *o)
{
    if ((gUnk_03000437 < gUnk_03000450 || gUnk_0300042C != 0) && gUnk_0300042A != 0) {
        u8 *e = gUnk_08660E8C[(s16)gUnk_0300043C];
        u16 *p;
        s32 v;
        u32 c;

        gUnk_03000431 = e[1];
        gUnk_03000436 = e[0];
        gUnk_0300042A = 0;
        if (gUnk_03000433 != 0 && gUnk_03000436 != 4)
            sub_0804A644(o, 5, 0, gUnk_0300042F, gUnk_08660EA8);
        else
            sub_0804A644(o, 7, 1, gUnk_0300042F, gUnk_08660EA8);
        o->x0A = 0;
        gUnk_0300043E = c = gUnk_0300043C;
        p = &gUnk_0300043C;
        if ((s16)*p < gUnk_03000450 - 1)
            v = (u16)c + 1;
        else
            v = 0;
        *p = v;
    } else {
        sub_0804A644(o, 4, o->x40, gUnk_0300042F, gUnk_08660EA8);
    }
}
