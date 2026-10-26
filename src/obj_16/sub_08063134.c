#include "player.h"

struct Cmd {
    u8 x00;
    u8 pad01;
    u16 x02;
    u8 pad04[0x18];
    u32 x1C;
    u8 pad20[0x8];
};

extern struct Player *gUnk_030019AC;

void *memset(void *, int, u32);
void sub_0803ED98(struct Player *, struct Cmd *, u16);

void sub_08063134(u16 a)
{
    struct Cmd c0;
    struct Cmd c1;
    struct Player *p;

    if (a == 0) {
        struct Cmd *s = &c0;
        memset(s, 0, sizeof(*s));
        s->x00 = 0x25;
        s->x02 = 0x1E8;
        s->x1C = 0x100800;
        sub_0803ED98(gUnk_030019AC, s, 0x1E8);
        gUnk_030019AC->x34--;
        if ((s8)gUnk_030019AC->x34 <= 0)
            gUnk_030019AC->x50 = 0x15400;
        p = gUnk_030019AC;
    } else {
        struct Cmd *s = &c1;
        memset(s, 0, sizeof(*s));
        s->x00 = 0x25;
        s->x02 = 0x1E9;
        s->x1C = 0x200800;
        sub_0803ED98(gUnk_030019AC, s, 0x1E9);
        gUnk_030019AC->x34--;
        if ((s8)gUnk_030019AC->x34 <= 0)
            gUnk_030019AC->x50 = 0x15400;
        p = gUnk_030019AC;
    }
    p->x4C = -1;
    p->x5C &= 0xFFFFFF00;
}
