#include "player.h"

extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);

extern struct Player *gUnk_030019AC;

void sub_08053728(struct Player *p)
{
    if (!sub_08052A64(p) && !sub_080527DC(p)) {
        if (p->x40 == 0) {
            if (p->x < gUnk_030019AC->x)
                sub_0804A644(p, 7, 1, gUnk_030003AD, gUnk_080B77F4);
        } else if (p->x > gUnk_030019AC->x)
            sub_0804A644(p, 7, 0, gUnk_030003AD, gUnk_080B77F4);
    }
}
