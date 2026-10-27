#include "player.h"

extern struct Player *gUnk_030019AC;
struct G {
    u32 pad_00[2];
    u32 x08;
};
extern struct G gUnk_030006F0;
extern u8 gUnk_03000718;
extern u8 gUnk_086695D8[];

void sub_0806F01C(struct Player *o);
u8 sub_08006C30(struct Player *p, s32 *pos, s32 *out);
void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);

void sub_0806F2D4(struct Player *o)
{
    s32 pos[2];
    s32 out[2];

    sub_0806F01C(o);
    *(u32 *)(o->x84 + 8) |= 0x8000;
    pos[0] = ((o->x + o->x30) >> 8) + (((u8 *)o->x84)[1] >> 1);
    pos[1] = (o->y >> 8) + 4;
    o->x41 = sub_08006C30(o, pos, out);
    if (o->x41 == 0x31) {
        o->x40 ^= 1;
        o->x0A ^= 1;
    } else if (o->x41 == 0x2C || o->x41 == 0x32) {
        o->y = out[1] << 8;
        sub_0804A644(o, 1, o->x40, gUnk_03000718, gUnk_086695D8);
        o->x5C = 0x102000;
        gUnk_030006F0.x08 = 0;
        if (o->x3D == gUnk_030019AC->x43) {
            gUnk_030019AC->x43 = -1;
            gUnk_030019AC->y = o->y - 0x1E00;
            gUnk_030019AC->oam.y = gUnk_030019AC->y >> 8;
        }
    } else if (o->x41 == 0x2D || o->x41 == 0x33) {
        o->x = ((out[0] - (((u8 *)o->x84)[1] >> 1)) + 4) << 8;
        sub_0804A644(o, 2, o->x40, gUnk_03000718, gUnk_086695D8);
        o->x5C = 0x102000;
    } else {
        pos[0] = (o->x >> 8) + (((u8 *)o->x84)[1] >> 1);
        pos[1] = ((o->y + o->x32) >> 8) + 4;
        o->x41 = sub_08006C30(o, pos, out);
        if (o->x41 == 0x31) {
            o->x40 ^= 1;
            o->x0A ^= 1;
        } else if (o->x41 == 0x2C || o->x41 == 0x32) {
            o->y = out[1] << 8;
            sub_0804A644(o, 1, o->x40, gUnk_03000718, gUnk_086695D8);
            o->x5C = 0x102000;
            gUnk_030006F0.x08 = 0;
            if (o->x3D == gUnk_030019AC->x43) {
                gUnk_030019AC->x43 = -1;
                gUnk_030019AC->y = o->y - 0x1E00;
                gUnk_030019AC->oam.y = gUnk_030019AC->y >> 8;
            }
        } else if (o->x41 == 0x2D || o->x41 == 0x33) {
            o->x = ((out[0] - (((u8 *)o->x84)[1] >> 1)) + 4) << 8;
            sub_0804A644(o, 2, o->x40, gUnk_03000718, gUnk_086695D8);
            o->x5C = 0x102000;
        }
    }
}
