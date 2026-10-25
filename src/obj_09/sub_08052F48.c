#include "player.h"

struct Obj09Anim {
    u8 pad00[0x38];
};

struct Vec32 {
    s32 x;
    s32 y;
};

struct TileMap {
    u8 *tiles;
};

extern u8 gUnk_030003AD;
extern struct Obj09Anim gUnk_080B77F4[];
extern struct Vec32 gUnk_03000398;
extern struct TileMap *gUnk_030003A4;
extern s16 gUnk_03001720;  /* level width, px */

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, struct Obj09Anim *table);

u8 sub_08052F48(struct Player *o, u8 flag)
{
    u8 tx = (o->x >> 11) + 1;
    u8 ty = o->y >> 11;
    u8 t = gUnk_030003A4->tiles[tx + ty * (gUnk_03001720 >> 3)];

    if (o->x40 == 0) {
        if (gUnk_03000398.y > o->y - 0x1000) {
            t &= 0xC;
            if (t == 0)
                return 0;
            if (t == 4) {
                sub_0804A644(o, 14, o->x40, gUnk_030003AD, gUnk_080B77F4);
                o->x5C &= ~0xF;
                o->x4C = -1;
                o->y -= 0x100;
                return 1;
            }
            if (t == 8) {
                sub_0804A644(o, 15, o->x40, gUnk_030003AD, gUnk_080B77F4);
                return 1;
            }
            if (flag) {
                sub_0804A644(o, 52, o->x40, gUnk_030003AD, gUnk_080B77F4);
                return 1;
            }
        } else {
            t &= 3;
            if (t == 0)
                return 0;
            if (t == 1) {
                sub_0804A644(o, 14, o->x40, gUnk_030003AD, gUnk_080B77F4);
                o->x5C &= ~0xF;
                o->x4C = -1;
                o->y -= 0x100;
                return 1;
            }
            if (t == 2) {
                sub_0804A644(o, 15, o->x40, gUnk_030003AD, gUnk_080B77F4);
                return 1;
            }
            if (flag) {
                sub_0804A644(o, 52, o->x40, gUnk_030003AD, gUnk_080B77F4);
                return 1;
            }
        }
    } else {
        if (gUnk_03000398.y > o->y - 0x1000) {
            t &= 0xC0;
            if (t == 0)
                return 0;
            if (t == 0x40) {
                sub_0804A644(o, 14, o->x40, gUnk_030003AD, gUnk_080B77F4);
                o->x5C &= ~0xF;
                o->x4C = -1;
                o->y -= 0x100;
                return 1;
            }
            if (t == 0x80) {
                sub_0804A644(o, 15, o->x40, gUnk_030003AD, gUnk_080B77F4);
                return 1;
            }
            if (flag) {
                sub_0804A644(o, 52, o->x40, gUnk_030003AD, gUnk_080B77F4);
                return 1;
            }
        } else {
            t &= 0x30;
            if (t == 0)
                return 0;
            if (t == 0x10) {
                sub_0804A644(o, 14, o->x40, gUnk_030003AD, gUnk_080B77F4);
                o->x5C &= ~0xF;
                o->x4C = -1;
                o->y -= 0x100;
                return 1;
            }
            if (t == 0x20) {
                sub_0804A644(o, 15, o->x40, gUnk_030003AD, gUnk_080B77F4);
                return 1;
            }
            if (flag) {
                sub_0804A644(o, 52, o->x40, gUnk_030003AD, gUnk_080B77F4);
                return 1;
            }
        }
    }
    return 0;
}
