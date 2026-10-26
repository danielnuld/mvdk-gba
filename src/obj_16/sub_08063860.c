#include "player.h"

extern u8 gUnk_03001D48;
extern u8 gUnk_030006B9;
extern u8 gUnk_08663C88[];

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);
u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);
u8 sub_08062D8C(struct Player *);

void sub_08063860(struct Player *o)
{
    if (!sub_08062D8C(o)) {
        if (o->x54 == 6) {
            gUnk_03001D48++;
            sub_08038DF4(0xFF, 0xC0, 0, (o->x >> 8) + 0xC, o->y << 8 >> 16, 0);
        } else if (o->x0C & 1) {
            sub_0804A644(o, 4, o->x40 ^ 1, gUnk_030006B9, gUnk_08663C88);
        }
    }
}