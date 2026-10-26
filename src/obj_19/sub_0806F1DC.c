#include "player.h"

struct G {
    u32 pad_00[2];
    u32 x08;
    u32 x0C;
    u8 x10;
};
extern struct G gUnk_030006F0;
extern u8 gUnk_03000718;
extern u8 gUnk_086695D8[];

void sub_0806F01C(struct Player *o);
u8 sub_08006C30(struct Player *p, s32 *pos, s32 *out);
void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);

void sub_0806F1DC(struct Player *o)
{
    s32 pos[2];
    s32 out[2];

    sub_0806F01C(o);
    pos[0] = (o->x >> 8) + (((u8 *)o->x84)[1] >> 1);
    pos[1] = (o->y >> 8) + 4;
    o->x41 = sub_08006C30(o, pos, out);
    if (o->x41 == 0x31) {
        o->x40 ^= 1;
        o->x -= o->x30;
    } else if (o->x41 == 0x2E || o->x41 == 0x34) {
        if (o->x30 > 0) {
            gUnk_030006F0.x10 = o->x0A = 1;
        } else {
            gUnk_030006F0.x10 = o->x0A = 0;
        }
        sub_0804A644(o, 3, o->x40, gUnk_03000718, gUnk_086695D8);
        o->x5C = 0x102000;
        gUnk_030006F0.x08 = 0x8000;
    } else if (o->x41 == 0x2F || o->x41 == 0x35) {
        if (o->x30 > 0) {
            gUnk_030006F0.x10 = o->x0A = 0;
        } else {
            gUnk_030006F0.x10 = o->x0A = 1;
        }
        sub_0804A644(o, 4, o->x40, gUnk_03000718, gUnk_086695D8);
        o->x5C = 0x102000;
        gUnk_030006F0.x08 = 0x8000;
    }
}
