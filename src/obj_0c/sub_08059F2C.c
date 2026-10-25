#include "player.h"

extern struct Player *gUnk_030019AC;
extern u8 gUnk_03000435;
extern u16 gUnk_03000428;
extern u16 gUnk_0300042C;
extern u8 gUnk_0300042A;
extern u8 gUnk_03000433;

u8 sub_0805A304(struct Player *o);
void sub_0805A594(struct Player *o);

void sub_08059F2C(struct Player *o)
{
    u16 ax, bx;
    s32 d;

    ax = o->x + ((((s16 *)o->x64)[3] - ((s16 *)o->x64)[2]) >> 1);
    bx = gUnk_030019AC->x + ((((s16 *)gUnk_030019AC->x64)[3] - ((s16 *)gUnk_030019AC->x64)[2]) >> 1);
    if (sub_0805A304(o))
        return;
    if (gUnk_03000435 != 0)
        gUnk_03000435 ^= 1;
    if (gUnk_03000428 != 0)
        return;
    if (gUnk_0300042C != 0) {
        gUnk_03000428 = 0x3C;
        gUnk_0300042A = 1;
        gUnk_03000433 ^= 1;
        sub_0805A594(o);
    } else {
        d = (s16)ax - (s16)bx;
        if ((u32)(d + 0xFFFFEFFF) <= 0xFFE) {
            gUnk_03000428 = 0xB4;
            gUnk_0300042A = 1;
            gUnk_03000433 = 1;
            sub_0805A594(o);
        } else if (d < -0x1000 && d > -0x2000) {
            gUnk_03000428 = 0xB4;
            gUnk_0300042A = 1;
            gUnk_03000433 = 0;
            sub_0805A594(o);
        }
    }
}
