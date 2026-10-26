#include "player.h"

extern u8 gUnk_030004E8;
extern u8 gUnk_030004E9;
extern u16 gUnk_030004F2;
extern u8 gUnk_0854301C[];
extern u8 gUnk_086622A8[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_0805DD94(struct Player *o)
{
    gPlayer->x99 = 0;
    gUnk_030004F2 = gUnk_0854301C[1];
    gUnk_030004E8 = 0;
    sub_0804A644(o, 1, o->x40, gUnk_030004E9, gUnk_086622A8);
    sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
}
