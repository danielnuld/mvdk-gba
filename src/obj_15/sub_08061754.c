#include "player.h"

extern s16 gUnk_03000692;
extern s8 *gUnk_03000688;
extern u8 gUnk_0300068D;
extern u8 gUnk_086637A0[];

u8 sub_08061AD0(struct Player *o);
u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_08061754(struct Player *o)
{
    if (sub_08061AD0(o) == 0) {
        if (o->x54 == 6) {
            if (((s8 *)gUnk_03000688)[gUnk_03000692 * 4] == 8)
                sub_08038DF4(0xFF, 0xC0, 0, (o->x >> 8) + 0xC, o->y >> 8, 0);
            else
                sub_08038DF4(0xFF, 0xC0, 1, (o->x >> 8) + 0x34, o->y >> 8, 0);
        } else if (o->x0C & 1) {
            sub_0804A644(o, 4, o->x40 ^ 1, gUnk_0300068D, gUnk_086637A0);
        }
    }
}
