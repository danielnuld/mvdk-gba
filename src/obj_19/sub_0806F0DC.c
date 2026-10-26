#include "player.h"

extern u8 gUnk_030006F0[];
extern u8 gUnk_03000718;
extern u8 gUnk_086695D8[];

u8 sub_08006C30(struct Player *p, s32 *pos, s32 *out);
void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);

void sub_0806F0DC(struct Player *o)
{
    s32 pos[2];
    s32 out[2];
    

    pos[0] = (o->x >> 8) + (((u8 *)o->x84)[1] >> 1);
    pos[1] = (o->y >> 8) + 4;
    *(u32 *)(o->x84 + 8) |= 0x8000;
    o->x41 = sub_08006C30(o, pos, out);
    if (o->x41 == 0x31) {
        o->x0A ^= 1;
        o->y -= o->x32;
    } else if (o->x41 == 0x2E || o->x41 == 0x34) {
        if (o->x32 > 0) {
            gUnk_030006F0[0x10] = o->x40 = 1;
        } else {
            gUnk_030006F0[0x10] = o->x40 = 0;
        }
        sub_0804A644(o, 3, o->x40, gUnk_03000718, gUnk_086695D8);
        o->x5C = 0x102000;
    } else if (o->x41 == 0x2F || o->x41 == 0x35) {
        if (o->x32 > 0) {
            gUnk_030006F0[0x10] = o->x40 = 0;
        } else {
            gUnk_030006F0[0x10] = o->x40 = 1;
        }
        sub_0804A644(o, 4, o->x40, gUnk_03000718, gUnk_086695D8);
        o->x5C = 0x102000;
    }
}
