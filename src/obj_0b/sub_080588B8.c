#include "player.h"

struct Anim {
    u32 x00;
    u32 x04;
    struct OamData *x08;
    u32 x0C;
    u16 x10;
    u16 x12;
    u8 x14;
    u8 x15;
    u8 x16;
    u8 x17;
    u8 pad_18[0x20];
};

extern u16 gUnk_030003D0[];
extern s8 gUnk_03001C7C;
extern u8 gUnk_03000420;
extern u8 gUnk_03000421;
extern u8 gUnk_03000422;
extern struct Anim gUnk_08660A68[];
extern struct Player *gUnk_030019AC;

void sub_08039B64(u32 slot);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_080588B8(struct Player *o)
{
    o->x4C = -1;
    if (o->x54 >= gUnk_030003D0[*(s8 *)&o->x0A]) {
        if (gUnk_03001C7C != 0) {
            sub_08039B64(o->x3D);
            return;
        }
        if (o->x04 == 0)
            sub_0804A644(o, 3, 0, gUnk_03000420, gUnk_08660A68);
        else if (o->x04 == 1)
            sub_0804A644(o, 4, 0, gUnk_03000421, gUnk_08660A68);
        else
            sub_0804A644(o, 5, 0, gUnk_03000422, gUnk_08660A68);
        gPlayer[o->x3D].x99 = 1;
    } else if (o->x54 + 10 == gUnk_030003D0[*(s8 *)&o->x0A] && *(s8 *)&o->x0A == 0)
        o->x = gUnk_030019AC->x;
}
