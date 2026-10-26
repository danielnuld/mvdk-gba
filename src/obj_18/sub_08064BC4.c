#include "obj18.h"

extern u32 gUnk_03001A1C;
extern struct Player *gUnk_030019AC;

void sub_0804A4E0(struct Player *p);
void sub_0804A580(struct Player *p, s32 a);

u32 sub_08064BC4(struct Player *o)
{
    s16 *hb;
    u8 f;

    ((struct AnimEntry *)o->xA0)->x30(o);
    if (gUnk_03001A1C & 0x1000)
        goto zero;
    o->x54 = (o->x54 + 1) & 0x7FFF;
    f = 0;
    if ((u16)(gUnk_030019AC->x04 - 0x198) <= 1)
        f = 1;
    if (f != 0)
        goto zero;
    sub_0804A4E0(o);
    sub_0804A580(o, 0);
    goto tail;
zero:
    o->x32 = 0;
    o->x30 = 0;
tail:
    hb = (s16 *)o->hitbox;
    o->boxLeft = o->x + hb[2];
    o->boxRight = o->x + hb[3];
    o->boxTop = o->y + hb[0];
    o->boxBottom = o->y + hb[1];
}
