#include "player.h"

struct Mario {
    u8 pad_00[0x38];
    u8 x38;
    u8 x39;
    u8 x3A;
    u8 pad_3B;
    u16 x3C;
    u8 pad_3E;
    u8 x3F;
};

extern struct Mario *gUnk_030006E0;
extern u8 gUnk_03001D54;
extern const u8 gUnk_086647BC[];

void *memset(void *, int, u32);
u32 sub_080410B4(s32 slot, u32 id, u32 vol);
s8 sub_08044238(struct Player *o, void *buf);
void sub_0804A748(void *box, struct Player *o, u32 anim, u8 dir, u8 x3f, const u8 *tab);
void sub_08039B64(u8 index);

void sub_0806509C(struct Player *o)
{
    u8 buf[0x28];
    s32 ix;
    s32 v;

    memset(buf, 0, 0x28);
    ix = o->x >> 8;
    if ((u32)(ix + 0x20) > 0x110) {
        if (gUnk_030006E0->x38 == 0) {
            if (ix < -0x20)
                gUnk_03001D54 = 1;
            else
                gUnk_03001D54 = 2;
            gUnk_030006E0->x3C = 0;
            sub_080410B4(o->x3D, 0xBD, 0);
        } else {
            sub_080410B4(o->x3D, 0xBB, 0);
        }
        gUnk_030006E0->x39 = 0;
        sub_08039B64(o->x3D);
        return;
    }
    if ((u32)(ix - 1) <= 0xCF) {
        v = sub_08044238(o, buf);
        if (v == 0)
            goto store;
        sub_0804A748((u8 *)gUnk_030006E0 + 0x6C, o, 1, (u8)o->x40, gUnk_030006E0->x3F, gUnk_086647BC);
    }
    v = 0x100000;
store:
    o->x5C = v;
}
