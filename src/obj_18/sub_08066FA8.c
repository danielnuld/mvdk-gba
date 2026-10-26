#include "gameworld.h"

extern const u8 gUnk_086641E8[];

void sub_0804A748(struct WorldSub *w, struct Player *o, u32 a, u32 b, u32 c, const u8 *tbl);

void sub_08066FA8(struct Player *o)
{
    if (o->x0C & 1) {
        sub_0804A748(gUnk_030006E0->subs, o, 4, (u8)o->x40, gUnk_030006E0->x11, gUnk_086641E8);
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
    }
}
