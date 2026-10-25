#include "player.h"

struct AnimEntry;

void sub_0804A644(struct Player *p, s16 anim, u8 flip, u8 palette, const struct AnimEntry *table);
u8 sub_0804E018(struct Player *p);

extern u8 gUnk_03000386;
extern u8 gUnk_03000387;
extern s32 gUnk_03001B88;
extern s32 gUnk_03001BA4;
extern struct Player *gUnk_030019AC;
extern const struct AnimEntry gUnk_080B5F80[];

#define ABSDIFF(a, b) ((a) - (b) >= 0 ? (a) - (b) : (b) - (a))

void sub_0804DB08(struct Player *p)
{
    if (sub_0804E018(p)) {
        sub_0804A644(p, 0xD, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (ABSDIFF(gUnk_03001BA4, gUnk_030019AC->x >> 8) > 0x28) {
        sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if ((p->x >> 8) - gUnk_03001BA4 - 8 > 0) {
        if (p->x30 > 0) {
            p->x40 ^= 1;
            p->oam.hFlip ^= 1;
        }
    } else {
        if (p->x30 < 0) {
            p->x40 ^= 1;
            p->oam.hFlip ^= 1;
        }
    }
    if (gUnk_03000387 != 1) {
        sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (ABSDIFF((p->y >> 8) - gUnk_03001B88, 0x10) <= 1 && ABSDIFF((p->x >> 8) - gUnk_03001BA4, 8) <= 4)
        sub_0804A644(p, 0x26, p->x40, gUnk_03000386, gUnk_080B5F80);
}
