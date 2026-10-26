#include "player.h"

struct AnimReq {
    u8 x00;
    u8 x01;
    u16 x02;
    u8 pad_04[0x18];
    u32 x1C;
    u8 pad_20[0x8];
};

extern struct Player *gUnk_030019AC;

void *memset(void *, int, u32);
void sub_0803ED98(struct Player *, struct AnimReq *, u16);

void sub_080647D4(s16 a)
{
    struct AnimReq r1;
    struct AnimReq r2;
    struct Player *o;

    if (a == 0) {
        struct AnimReq *r = &r1;
        memset(r, 0, sizeof(*r));
        r->x00 = 0x25;
        r->x02 = 0x1E8;
        r->x1C = 0x100800;
        sub_0803ED98(gUnk_030019AC, r, 0x1E8);
        gUnk_030019AC->x34 = 0;
        if ((s8)gUnk_030019AC->x34 <= 0)
            gUnk_030019AC->x50 = 0x15400;
        o = gUnk_030019AC;
    } else {
        struct AnimReq *r = &r2;
        memset(r, 0, sizeof(*r));
        r->x00 = 0x25;
        r->x02 = 0x1E9;
        r->x1C = 0x200800;
        sub_0803ED98(gUnk_030019AC, r, 0x1E9);
        gUnk_030019AC->x34 = 0;
        if ((s8)gUnk_030019AC->x34 <= 0)
            gUnk_030019AC->x50 = 0x15400;
        o = gUnk_030019AC;
    }
    o->x4C = -1;
    o->x5C &= 0xFFFFFF00;
}
