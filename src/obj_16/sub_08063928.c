#include "player.h"

extern s16 gUnk_03001720;
extern u32 gUnk_03001938;

void sub_08071E14(u32 a);

void sub_08063928(struct Player *o)
{
    if (o->x >> 8 > gUnk_03001720) {
        o->x = (gUnk_03001720 + 1) << 8;
        gUnk_03001938 |= 0x20000;
        sub_08071E14(0x12);
    }
}
