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
void sub_0803ED98(struct Player *, struct AnimReq *);

void sub_0805CA0C(s16 a)
{
    struct AnimReq r1;
    struct AnimReq r2;
    struct AnimReq *r;
    u32 v;

    if (a == 0) {
        r = &r1;
        memset(r, 0, sizeof(*r));
        r->x00 = 0x25;
        v = 0x1E8;
        r->x02 = v;
        r->x1C = 0x100800;
        sub_0803ED98(gUnk_030019AC, r);
        gUnk_030019AC->x34--;
        if ((s8)gUnk_030019AC->x34 <= 0)
            gUnk_030019AC->x50 = 0x15400;
        v = (u32)gUnk_030019AC;
    } else {
        r = &r2;
        memset(r, 0, sizeof(*r));
        r->x00 = 0x25;
        v = 0x1E9;
        r->x02 = v;
        r->x1C = 0x200800;
        sub_0803ED98(gUnk_030019AC, r);
        gUnk_030019AC->x34--;
        if ((s8)gUnk_030019AC->x34 <= 0)
            gUnk_030019AC->x50 = 0x15400;
        v = (u32)gUnk_030019AC;
    }
    ((struct Player *)v)->x4C = -1;
    ((struct Player *)v)->x5C &= 0xFFFFFF00;
}
