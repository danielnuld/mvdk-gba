#include "player.h"

extern u8 gUnk_030006B9;
extern u8 gUnk_030006B8;
extern u16 gUnk_030006C2;
extern u8 gUnk_0854301C[];
extern u8 gUnk_08663C88[];

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_080636A4(struct Player *o)
{
    ((struct Player *)gPlayer)->x99 = 0;
    gUnk_030006C2 = gUnk_0854301C[1];
    gUnk_030006B8 = 0;
    sub_0804A644(o, 1, o->x40, gUnk_030006B9, gUnk_08663C88);
    sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
}