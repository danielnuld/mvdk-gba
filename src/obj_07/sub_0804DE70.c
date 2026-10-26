#include "player.h"

struct AnimEntry;

struct ActionList {
    u8 pad_00[0xC];
    u32 x0C;
};

void sub_0804A644(struct Player *p, s16 anim, u8 flip, u8 palette, const struct AnimEntry *table);
u32 sub_08031740(s32 *);

extern u32 gUnk_03001A1C;
extern s16 gUnk_03000378;
extern u8 gUnk_03000386;
extern u8 gUnk_03000387;
extern const struct AnimEntry gUnk_080B5F80[];

u8 sub_0804DE70(struct Player *p)
{
    struct Player *o;

    if ((gUnk_03001A1C & 0x800) || gUnk_03000387 == 3) {
        sub_0804A644(p, 0x23, p->x40, gUnk_03000386, gUnk_080B5F80);
        return 1;
    }
    if (gUnk_03000378 > -1) {
        p->x5C &= ~0xFF;
        p->x4C = -1;
        return 0;
    }
    if (sub_08031740(&p->boxLeft)) {
        if (p->x40 == 0)
            sub_0804A644(p, 0x30, 1, gUnk_03000386, gUnk_080B5F80);
        else
            sub_0804A644(p, 0x30, 0, gUnk_03000386, gUnk_080B5F80);
        p->x5C |= 0x100000;
        gUnk_03000378 = 0;
        gUnk_03001A1C |= 0x4000000;
        return 1;
    }
    if (p->x4C > 0) {
        o = &gPlayer[p->x4C];
        if (o->x5C & 0x4000000) {
            p->x5C &= ~0xF;
            p->x4C = -1;
            return 0;
        }
        if (o->x00 == 0x65 || o->x00 == 0x68) {
            if (p->x40 == 0)
                sub_0804A644(p, 0x31, 1, gUnk_03000386, gUnk_080B5F80);
            else
                sub_0804A644(p, 0x31, 0, gUnk_03000386, gUnk_080B5F80);
            gUnk_03000378 = 0;
            gUnk_03001A1C |= 0x4000000;
            return 1;
        }
        if (o->x00 == 0x96) {
            p->x5C &= ~0xF;
            p->x4C = -1;
            return 0;
        }
        if (o->x00 == 0xB9) {
            p->x5C &= ~0xF;
            p->x4C = -1;
            return 0;
        }
        if (!(((struct ActionList *)o->x84)->x0C & 0x1000000)) {
            if (p->x40 == 0)
                sub_0804A644(p, 0x30, 1, gUnk_03000386, gUnk_080B5F80);
            else
                sub_0804A644(p, 0x30, 0, gUnk_03000386, gUnk_080B5F80);
            p->x5C |= 0x100000;
            gUnk_03000378 = 0;
            gUnk_03001A1C |= 0x4000000;
            return 1;
        }
    }
    return 0;
}
