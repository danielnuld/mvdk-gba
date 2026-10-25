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
extern u16 gUnk_030005DE;
extern struct Player *gUnk_03001D10[];

void *memset(void *, int, u32);
void sub_0803ED98(struct Player *, struct Cmd *, u16);

void sub_0805F2B4(u16 a)
{
    struct Cmd c0;
    struct Cmd c1;
    struct Cmd c2;
    struct Cmd c3;
    struct Cmd c4;
    struct Player *p;
    struct Cmd *s;

    if (a == 0) {
        s = &c0;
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
        s = &c1;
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
    gUnk_030005DE = 0xB4;
    if (gUnk_03001D10[0]->x00 == 0xB2 && gUnk_03001D10[0]->x04 == 0x14) {
        s = &c2;
        memset(s, 0, sizeof(*s));
        s->x02 = 0x18;
        sub_0803ED98(gUnk_03001D10[0], s, 0x18);
    } else if (gUnk_03001D10[1]->x00 == 0xB4 && gUnk_03001D10[1]->x04 == 0x14) {
        s = &c3;
        memset(s, 0, sizeof(*s));
        s->x02 = 0x18;
        sub_0803ED98(gUnk_03001D10[1], s, 0x18);
    } else if (gUnk_03001D10[2]->x00 == 0xB6 && gUnk_03001D10[2]->x04 == 0x14) {
        s = &c4;
        memset(s, 0, sizeof(*s));
        s->x02 = 0x18;
        sub_0803ED98(gUnk_03001D10[2], s, 0x18);
    }
}
