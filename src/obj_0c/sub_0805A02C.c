#include "player.h"

extern u8 gUnk_0300042F;
extern u8 gUnk_08660EA8[];
extern u8 gUnk_03000433;
extern u8 gUnk_03000436;

u8 sub_0805A304(struct Player *o);
u8 sub_08038DF4(u32, u32, u32, u32, u32, u32);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0805A02C(struct Player *o)
{
    if (!sub_0805A304(o)) {
        if (o->x54 == 6) {
            if (gUnk_03000433 != 0 && gUnk_03000436 != 4)
                sub_08038DF4(0xFF, 0xA0, 0, (u16)((o->x >> 8) + 0xC), (u16)(o->y << 8 >> 16), 0);
            else
                sub_08038DF4(0xFF, 0xA0, 1, (u16)((o->x >> 8) + 0x2C), (u16)(o->y << 8 >> 16), 0);
        } else if (o->x0C & 1) {
            u16 t = o->x54;
            sub_0804A644(o, 4, o->x40 ^ 1, gUnk_0300042F, gUnk_08660EA8);
            o->x54 = t;
        }
    }
}
