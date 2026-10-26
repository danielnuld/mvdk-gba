#include "global.h"

u8 *sub_08002390(s32 *point, s32 *tile, s32 *index);

struct Obj {
    u8 pad0[4];
    s16 x04;
    u8 pad1[0xE];
    u32 x14;
    u8 pad2[8];
    s32 x20;
    s32 x24;
    u8 pad3[0x5C];
    u8 *x84;
    u8 pad4[0xA];
    s16 x92;
};

void sub_0800249C(struct Obj *o)
{
    s32 p[2];
    s32 t[2];
    s32 idx;
    u8 *r;

    p[0] = (o->x20 >> 8) + (o->x84[1] >> 1);
    p[1] = (o->x24 >> 8) + (o->x84[2] >> 1);
    while ((r = sub_08002390(p, t, &idx)) != NULL) {
        if (r[4] == 0) {
            s32 v;

            if (o->x04 == 0)
                v = t[1] + 8;
            else
                v = t[1] - 4;
            o->x14 = v << 8;
            break;
        }
        if (o->x04 == 0)
            p[1] -= 8;
        else
            p[1] += 8;
    }
    p[0] = (o->x20 >> 8) + (o->x84[1] >> 1);
    p[1] = (o->x24 >> 8) + (o->x84[2] >> 1);
    while (1) {
        r = sub_08002390(p, t, &idx);
        if (r == NULL)
            return;
        if (r[4] == 0) {
            if (o->x04 == 1)
                o->x92 = t[1] + 8;
            else
                o->x92 = t[1] - 4;
            return;
        }
        if (o->x04 == 1)
            p[1] -= 8;
        else
            p[1] += 8;
    }
}
