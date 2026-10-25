#include "player.h"

struct A748Entry {
    s32 x00;
    u8 pad[0x34];
};

extern u8 gUnk_03000386;
extern struct A748Entry gUnk_080B5F80[];

void sub_0804A644(struct Player *p, s16 a, u8 b, u8 c, struct A748Entry *e);
extern s16 gUnk_030012E4;
extern s16 gUnk_0300170C;  /* level height, px */
extern u8 gUnk_03001BCC;

void sub_0804F6D0(struct Player *p)
{
    if (p->y >> 8 >= gUnk_030012E4) {
        sub_0804A644(p, 0x28, p->x40, gUnk_03000386, gUnk_080B5F80);
        p->y = gUnk_0300170C << 8;
        gUnk_03001BCC++;
    }
}
