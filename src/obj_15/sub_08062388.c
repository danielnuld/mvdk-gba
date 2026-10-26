#include "player.h"

extern u32 gUnk_030019A0;
extern u8 gUnk_030019EC;
extern u8 gUnk_0300197C;
extern u8 gUnk_0300068D;
extern u8 gUnk_086637A0[];

u8 sub_08061AD0(struct Player *o);
void sub_08003B78(u32 a);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_08062388(struct Player *o)
{
    if (sub_08061AD0(o) == 0) {
        if (o->x54 == 0x2C) {
            gUnk_030019A0 |= 0x1000;
            sub_08003B78(gUnk_030019EC);
            gUnk_030019EC ^= 1;
            sub_08071990(gUnk_030019EC + 0x5B, 8, 0x10, 0x40, 0, 0x80, 0);
            gUnk_0300197C = 4;
        } else if (o->x0C & 1) {
            sub_0804A644(o, 4, o->x40, gUnk_0300068D, gUnk_086637A0);
        }
    }
}
