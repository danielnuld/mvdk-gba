#include "player.h"

extern s32 gUnk_03000B6C;

void sub_08031A64(u32 amount, s32 x, s32 y);

void sub_08041288(struct Player *obj)
{
    if (obj->x4C > 0) {
        struct Player *o = &gPlayer[obj->x4C];
        struct Player *p = o;
        u32 n;
        s32 px, py;
        if (o->xAC == 0)
            p = &gPlayer[obj->x3D];
        n = p->xAC;
        gUnk_03000B6C += n * o->x0D;
        px = p->x >> 8;
        py = p->y >> 8;
        sub_08031A64(o->x0D * n, px, py);
        o->x0D <<= 1;
    }
}
