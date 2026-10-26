#include "obj20.h"

struct Cmd {
    u8 x00;
    u8 pad01;
    u16 x02;
    u8 pad04[0x18];
    u32 x1C;
    u8 pad20[0x8];
};

extern struct Tbl gUnk_086691BC;
extern u32 gUnk_03001A1C;
void *memset(void *, int, u32);
void sub_0803ED98(struct Player *, struct Cmd *, u16);

void sub_0806CD1C(struct Player *o)
{
    if (o->x0C & 1) {
        struct Cmd c;
        struct World *w;
        memset(&c, 0, sizeof(c));
        sub_0803ED98(*(struct Player **)((u8 *)gUnk_030006E4 + 4), &c, 0);
        gUnk_03001A1C &= ~0x20000000;
        w = gUnk_030006E4;
        sub_0804A748((u8 *)w + 0x18, o, 3, o->x40, w->pad_10, &gUnk_086691BC);
    }
}
