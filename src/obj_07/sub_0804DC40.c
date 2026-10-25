#include "player.h"

struct AnimEntry;

void sub_0804A644(struct Player *p, s16 anim, u8 flip, u8 palette, const struct AnimEntry *table);
u8 sub_0804E018(struct Player *p);
void sub_080410B4(s32 slot, s32 sound, s32 c);

extern u8 gUnk_03000386;
extern u8 gUnk_03000387;
extern s32 gUnk_03001B88;
extern s32 gUnk_03001BA4;
extern u8 gUnk_03001BC8;
extern struct Player *gUnk_03001BB0[];
extern struct Player *gUnk_030019AC;
extern const struct AnimEntry gUnk_080B5F80[];

#define ABSDIFF(a, b) ((a) - (b) >= 0 ? (a) - (b) : (b) - (a))

void sub_0804DC40(struct Player *p)
{
    s16 i;

    if (sub_0804E018(p)) {
        sub_0804A644(p, 0xD, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (ABSDIFF(gUnk_03001BA4, gUnk_030019AC->x >> 8) > 0x28 || gUnk_03000387 != 1) {
        sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (ABSDIFF((p->y >> 8) - gUnk_03001B88, 0x10) <= 1 && ABSDIFF((p->x >> 8) - gUnk_03001BA4, 8) <= 4) {
        for (i = 0; i < gUnk_03001BC8; i++) {
            if (i != (s8)p->x0A) {
                struct Player *o = gUnk_03001BB0[i];
                if (o->x04 == 0x27 && o->x54 <= 0x13)
                    return;
            }
        }
        sub_080410B4(p->x3D, 0x45, 0);
        sub_0804A644(p, 0x27, p->x40, gUnk_03000386, gUnk_080B5F80);
    }
}
