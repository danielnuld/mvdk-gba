#include "player.h"

extern u8 gUnk_03000480;
extern u8 gUnk_08661EB8[];

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

u8 sub_0805AF24(struct Player *o, u8 v)
{
    u16 t;

    switch (v & 0xF0) {
    case 0x10:
        if (o->x04 != 0xD) {
            o->x = (o->x & 0xFFFFF800) + 0x400;
            t = o->x54;
            sub_0804A644(o, 0xD, 0, gUnk_03000480, gUnk_08661EB8);
            o->x54 = t;
        }
        return 1;
    case 0x20:
        if (o->x04 != 0xE) {
            o->x = (o->x & 0xFFFFF800) + 0x400;
            t = o->x54;
            sub_0804A644(o, 0xE, 0, gUnk_03000480, gUnk_08661EB8);
            o->x54 = t;
        }
        return 1;
    case 0x40:
        if (o->x04 != 0xC || o->x40 != 0) {
            t = o->x54;
            sub_0804A644(o, 0xC, 0, gUnk_03000480, gUnk_08661EB8);
            o->x54 = t;
        }
        return 1;
    case 0x80:
        if (o->x04 != 0xC || o->x40 != 1) {
            t = o->x54;
            sub_0804A644(o, 0xC, 1, gUnk_03000480, gUnk_08661EB8);
            o->x54 = t;
        }
        return 1;
    }
    return 0;
}
