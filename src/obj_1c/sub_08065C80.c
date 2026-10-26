#include "player.h"

struct Box {
    u8 pad_00[0x13];
    u8 x13;
    u8 pad_14[0x14];
};

struct Mario {
    u8 pad_00[0x40];
    u8 x40;
    u8 x41;
    u8 x42;
    u8 pad_43[0x11];
    u32 x54;
    u32 x58;
    u32 x5C;
};

extern struct Mario *gUnk_030006E0;
extern const u8 gUnk_086648A8[];
extern const u8 gUnk_08664A68[];
extern const u8 gUnk_08664C28[];

void sub_0804A748(void *box, struct Player *o, u32 anim, u8 dir, u8 x3f, const u8 *tab);
u32 sub_080410B4(s32 slot, u32 id, u32 vol);

void sub_08065C80(struct Player *o)
{
    u32 dir;
    s32 xs;

    if (o->x54 == 0x19 && o->x04 == 2)
        sub_080410B4(o->x3D, 0x98, 0);
    if (o->x0C & 1) {
        xs = o->x >> 8;
        dir = 1;
        if (xs <= 0x77)
            dir = 0;
        if (o->x00 == 0x1A) {
            if (o->x04 == 1) {
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 2, o->x40, gUnk_030006E0->x40, gUnk_086648A8);
            } else {
                gUnk_030006E0->x54 = sub_080410B4(o->x3D, 0x8A, 4);
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 3, dir, gUnk_030006E0->x40, gUnk_086648A8);
            }
        } else if (o->x00 == 0x1B) {
            if (o->x04 == 1) {
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 2, o->x40, gUnk_030006E0->x41, gUnk_08664A68);
            } else {
                gUnk_030006E0->x58 = sub_080410B4(o->x3D, 0x8A, 4);
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 3, dir, gUnk_030006E0->x41, gUnk_08664A68);
            }
        } else if (o->x00 == 0x1C) {
            if (o->x04 == 1) {
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 2, o->x40, gUnk_030006E0->x42, gUnk_08664C28);
            } else {
                gUnk_030006E0->x5C = sub_080410B4(o->x3D, 0x8A, 4);
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 3, dir, gUnk_030006E0->x42, gUnk_08664C28);
            }
        }
        ((struct Box *)o->x84)->x13 = 7;
    }
}
