#include "player.h"

struct Dims {
    u8 x00;
    u8 halfW;
    u8 h;
};

extern struct Player *gUnk_030019AC;
extern u8 gUnk_03001BC8;
extern struct Player *gUnk_03001BB0[];

/* 1 if another object of the list stands on our row between us and x, on Mario's side */
u8 sub_0804E8F8(struct Player *p, s32 x)
{
    s32 row = (p->y >> 8) + ((struct Dims *)p->x84)->h;
    s32 i;

    if (p->x > gUnk_030019AC->x) {
        for (i = 0; i < gUnk_03001BC8; i++) {
            struct Player *o = gUnk_03001BB0[i];
            if ((o->y >> 8) + ((struct Dims *)o->x84)->h == row && o->x3D != p->x3D && o->x00 != 0x96
                && o->x00 != 0 && o->x < p->x && o->x > x)
                return 1;
        }
    } else {
        for (i = 0; i < gUnk_03001BC8; i++) {
            struct Player *o = gUnk_03001BB0[i];
            if ((o->y >> 8) + ((struct Dims *)o->x84)->h == row && o->x3D != p->x3D && o->x00 != 0x96
                && o->x00 != 0 && o->x > p->x && o->x < x)
                return 1;
        }
    }
    return 0;
}
