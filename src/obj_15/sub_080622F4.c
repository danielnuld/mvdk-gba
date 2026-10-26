#include "player.h"

extern u16 gUnk_03000696;
extern u8 gUnk_0300068C;
extern u8 gUnk_0300068D;
extern u8 gUnk_0854301C[];
extern u8 gUnk_086637A0[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_080622F4(struct Player *o)
{
    gPlayer->x99 = 0;
    gUnk_03000696 = gUnk_0854301C[1];
    gUnk_0300068C = 0;
    sub_0804A644(o, 1, o->x40, gUnk_0300068D, gUnk_086637A0);
    sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
}
