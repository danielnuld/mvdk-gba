#include "player.h"

struct Pos {
    s32 x;
    s32 y;
};

extern u8 gUnk_03001AA0[];
extern s8 gUnk_030003B9;
extern struct Pos gUnk_03000398;
extern u8 gUnk_030003AD;
extern u8 gUnk_080B77F4[];

u8 sub_080527DC(struct Player *p);
u8 sub_08052A64(struct Player *p);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_08050404(struct Player *p)
{
    s32 d;

    if (sub_080527DC(p))
        return;
    if (sub_08052A64(p))
        return;
    if (gUnk_03001AA0[0x61])
        return;
    if (gUnk_030003B9 == 0)
        return;
    d = gUnk_03000398.x - p->x;
    if (d >= 0 ? d > 0x1800 : p->x - gUnk_03000398.x > 0x1800) {
        if (gUnk_03000398.x - p->x < 0) {
            if (p->x40 == 0)
                sub_0804A644(p, 10, 0, gUnk_030003AD, gUnk_080B77F4);
            else
                sub_0804A644(p, 9, 1, gUnk_030003AD, gUnk_080B77F4);
        } else {
            if (p->x40 == 1)
                sub_0804A644(p, 10, 1, gUnk_030003AD, gUnk_080B77F4);
            else
                sub_0804A644(p, 9, 0, gUnk_030003AD, gUnk_080B77F4);
        }
    } else {
        if (gUnk_03000398.x - p->x < 0)
            sub_0804A644(p, 7, 0, gUnk_030003AD, gUnk_080B77F4);
        else
            sub_0804A644(p, 7, 1, gUnk_030003AD, gUnk_080B77F4);
    }
}
