#include "player.h"

struct Unk03000368 {
    s32 x00;
    s32 x04;
};

struct ActionList {
    u8 x00;
    u8 x01;
};

extern struct Unk03000368 gUnk_03000368;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03000386;
extern u8 gUnk_080B5F80[];

u8 sub_0804DE70(struct Player *p);
void sub_0802BC64(u8, u32);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0800A258(void);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0804CFD0(struct Player *p)
{
    u32 side = (p->x5C & 0xF0) >> 4;
    u8 r = sub_0804DE70(p);

    if (r)
        return;
    if (p->x35) {
        s32 d;
        sub_0802BC64(p->x35 - 1, 2);
        p->x35 = r;
        p->x5C &= 0xFFFFFF00;
        d = p->x + (((struct ActionList *)p->x84)->x01 << 7) - gUnk_03000368.x00;
        if (d - 0x800 >= 0 ? d - 0x800 > 0x7FF : 0x800 - d > 0x7FF)
            sub_0804A644(p, 0x1B, p->x40, gUnk_03000386, gUnk_080B5F80);
        else
            sub_0804A644(p, 0x1C, p->x40, gUnk_03000386, gUnk_080B5F80);
        sub_080410B4(p->x3D, 0x45, 0);
    } else if (side & 4) {
        p->x5C &= 0xFFFFFF00;
        if (p->x04 == 0x16)
            sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
        else if ((s32)p->x50 > 0x9100) {
            sub_0804A644(p, 0x2D, p->x40, gUnk_03000386, gUnk_080B5F80);
            gUnk_03001A1C |= 0x2000000;
            sub_0800A258();
        } else if ((s32)p->x50 > 0x5100)
            sub_0804A644(p, 0x2B, p->x40, gUnk_03000386, gUnk_080B5F80);
        else
            sub_0804A644(p, 0x16, p->x40, gUnk_03000386, gUnk_080B5F80);
    } else if (side & 2) {
        p->x5C &= 0xFFFFFF00;
        sub_0804A644(p, 0x17, 1, gUnk_03000386, gUnk_080B5F80);
    } else if (side & 8) {
        p->x5C &= 0xFFFFFF00;
        sub_0804A644(p, 0x17, 0, gUnk_03000386, gUnk_080B5F80);
    } else if (p->x5C & 4) {
        p->x5C &= 0xFFFFFF00;
        if (p->x00 == 7 || p->x04 == 0x14 || p->x04 == 0x15)
            sub_0804A644(p, 0x18, p->x40, gUnk_03000386, gUnk_080B5F80);
    } else if (p->x43 > 0 && p->x04 == 0x16) {
        sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
    }
}
