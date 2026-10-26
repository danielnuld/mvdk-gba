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
extern u8 gUnk_03001D54;
extern const u8 gUnk_086648A8[];
extern const u8 gUnk_08664A68[];
extern const u8 gUnk_08664C28[];

void *memset(void *, int, u32);
void sub_0804A748(void *box, struct Player *o, u32 anim, u8 dir, u8 x3f, const u8 *tab);
void sub_08071D9C(u32 a);
void sub_08040FC0(u32 a, u32 b);
void sub_08039B64(u8 index);
s8 sub_08044238(struct Player *o, void *buf);

void sub_08065DFC(struct Player *o)
{
    u8 buf[0x28];
    s32 ix;

    memset(buf, 0, 0x28);
    ix = o->x >> 8;
    if ((u32)(ix + 0x20) > 0x130) {
        if (o->x00 == 0x1A)
            sub_08071D9C(gUnk_030006E0->x54);
        else if (o->x00 == 0x1B)
            sub_08071D9C(gUnk_030006E0->x58);
        else if (o->x00 == 0x1C)
            sub_08071D9C(gUnk_030006E0->x5C);
        gUnk_030006E0->x38--;
        sub_08039B64(o->x3D);
        return;
    }
    if ((u32)(ix - 1) > 0xDD) {
        o->x5C = 0x100000;
    } else if (gUnk_03001D54 == 0) {
        if (sub_08044238(o, buf)) {
            if (o->x00 == 0x1A) {
                sub_08071D9C(gUnk_030006E0->x54);
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 4, o->x40, gUnk_030006E0->x40, gUnk_086648A8);
            } else if (o->x00 == 0x1B) {
                sub_08071D9C(gUnk_030006E0->x58);
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 4, o->x40, gUnk_030006E0->x41, gUnk_08664A68);
            } else if (o->x00 == 0x1C) {
                sub_08071D9C(gUnk_030006E0->x5C);
                sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 4, o->x40, gUnk_030006E0->x42, gUnk_08664C28);
            }
            o->x5C = 0x100000;
        } else if (gUnk_03001D54 == 0) {
            o->x5C = 0;
        }
    }
    if (o->x00 == 0x1A)
        sub_08040FC0(gUnk_030006E0->x54, o->x);
    else if (o->x00 == 0x1B)
        sub_08040FC0(gUnk_030006E0->x58, o->x);
    else if (o->x00 == 0x1C)
        sub_08040FC0(gUnk_030006E0->x5C, o->x);
}
