#include "player.h"

u32 sub_080066FC(s32 *box, s32, s32, s32);

u8 sub_08046E18(struct Player *p)
{
    s32 box[4];
    s32 dx;
    struct Player *o;
    s32 ax, ay;

    box[0] = p->x + ((s16 *)p->x64)[2];
    box[1] = p->y + ((s16 *)p->x64)[0];
    box[2] = p->x + ((s16 *)p->x64)[3];
    box[3] = p->y + ((s16 *)p->x64)[1];
    dx = p->x30 < 0 ? -0x300 : p->x30 > 0 ? 0x300 : 0;
    if (sub_080066FC(box, dx, 0, 0))
        return 1;
    o = &gPlayer[p->x42];
    if (p->x42 == 0)
        return 0;
    ax = o->x - p->x >= 0 ? o->x - p->x : p->x - o->x;
    ay = (s32)o->x28 - (s32)p->x28;
    if (ay >= 0 ? ax > ay : ax > (s32)p->x28 - (s32)o->x28)
        return 0;
    if (p->x54 > 5 && p->x42 != 0)
        return 1;
    return 0;
}
