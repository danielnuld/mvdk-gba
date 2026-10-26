#include "gameworld.h"

extern const u8 gUnk_0854301C[];
extern const u8 gUnk_086641E8[];

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0804A748(struct WorldSub *w, struct Player *o, u32 a, u32 b, u32 c, const u8 *tbl);

void sub_08066F44(struct Player *o)
{
    gPlayer->x99 = 0;
    gUnk_030006E0->x1A = gUnk_0854301C[1];
    gUnk_030006E0->x10 = 0;
    sub_0804A748(gUnk_030006E0->subs, o, 1, (u8)o->x40, gUnk_030006E0->x11, gUnk_086641E8);
    sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
}
