#include "player.h"

struct Mario {
    u8 pad_00[0x38];
    u8 x38;
    u8 pad_39[7];
    u8 x40;
    u8 x41;
    u8 x42;
    u8 pad_43[0x11];
    u32 x54;
    u32 x58;
    u32 x5C;
};

extern struct Mario *gUnk_030006E0;
extern s16 gUnk_030012E4;
extern const u8 gUnk_086648A8[];
extern const u8 gUnk_08664A68[];
extern const u8 gUnk_08664C28[];

void sub_0804A748(void *box, struct Player *o, u32 anim, u8 dir, u8 x3f, const u8 *tab);
void sub_08071D9C(u32 a);
void sub_08039B64(u8 index);
u32 sub_080410B4(s32 slot, u32 id, u32 vol);

void sub_08065F8C(struct Player *o)
{
    u32 dir;

    if ((o->y >> 8) >= gUnk_030012E4) {
        gUnk_030006E0->x38--;
        if (o->x00 == 0x1A)
            sub_08071D9C(gUnk_030006E0->x54);
        else if (o->x00 == 0x1B)
            sub_08071D9C(gUnk_030006E0->x58);
        else if (o->x00 == 0x1C)
            sub_08071D9C(gUnk_030006E0->x5C);
        sub_08039B64(o->x3D);
        return;
    }
    if (o->x54 == 5)
        o->x5C = 0;
    if (((o->x5C & 0xF0) >> 4) & 4) {
        s32 xs = o->x >> 8;
        dir = 1;
        if (xs <= 0x77)
            dir = 0;
        if (o->x00 == 0x1A) {
            gUnk_030006E0->x54 = sub_080410B4(o->x3D, 0x8A, 4);
            sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 3, dir, gUnk_030006E0->x40, gUnk_086648A8);
        } else if (o->x00 == 0x1B) {
            gUnk_030006E0->x58 = sub_080410B4(o->x3D, 0x8A, 4);
            sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 3, dir, gUnk_030006E0->x41, gUnk_08664A68);
        } else if (o->x00 == 0x1C) {
            gUnk_030006E0->x5C = sub_080410B4(o->x3D, 0x8A, 4);
            sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 3, dir, gUnk_030006E0->x42, gUnk_08664C28);
        }
    }
}
