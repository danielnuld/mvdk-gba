#include "player.h"

extern struct Player *gUnk_030019AC;
extern struct Player *gUnk_03001C78;


u32 sub_080590EC(struct Player *o)
{
    struct Player *p = o;
    struct Player *q = p;
    if (((s8)gUnk_030019AC->x34 != 0 && !(((u32 *)gUnk_030019AC->x84)[3] & 0x1000000))
        || (s8)gUnk_03001C78->x34 != 0)
        ((void (*)(struct Player *))((u32 *)q->xA0)[0xD])(p);
}

