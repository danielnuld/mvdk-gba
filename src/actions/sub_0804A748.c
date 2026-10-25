#include "player.h"

/* 0x38-byte entries; +00 = the index of the object's action list (0x28-byte entries) */
struct A748Entry {
    s32 x00;
    u8 pad[0x34];
};

void sub_0804A644(struct Player *p, s16 a, u8 b, u8 c, struct A748Entry *e);

void sub_0804A748(u8 *list, struct Player *p, s16 a, u8 b, u8 c, struct A748Entry *e)
{
    sub_0804A644(p, a, b, c, e);
    if (list) {
        struct A748Entry *f = e + p->x04;
        p->x84 = (u32)(list + f->x00 * 0x28);
    }
}
