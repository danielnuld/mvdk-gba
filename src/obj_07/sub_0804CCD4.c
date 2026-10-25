#include "player.h"

extern u32 gUnk_03001A1C;
extern u8 gUnk_03001A50;
extern u8 gUnk_03000386;
extern u8 gUnk_03000387;
extern u8 gUnk_080B5F80[];

u8 sub_0804E018(struct Player *p);
u8 sub_0804DE70(struct Player *p);
u8 sub_0804F8A8(struct Player *p);
u8 sub_0804C5FC(struct Player *p);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_0804CCD4(struct Player *p)
{
    if (sub_0804E018(p)) {
        sub_0804A644(p, 0xD, p->x40, gUnk_03000386, gUnk_080B5F80);
        p->x43 = -1;
        p->x0B = -1;
        p->x4C = -1;
        return;
    }
    if ((gUnk_03001A1C & 0x800) || gUnk_03000387 == 3) {
        sub_0804A644(p, 0x39, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (sub_0804DE70(p))
        return;
    if (!sub_0804F8A8(p)) {
        sub_0804A644(p, 4, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (gUnk_03001A50 != 4) {
        sub_0804A644(p, 0x32, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (sub_0804C5FC(p))
        return;
    if (sub_0804E018(p)) {
        sub_0804A644(p, 0xD, p->x40, gUnk_03000386, gUnk_080B5F80);
        return;
    }
    if (p->x54 > 5)
        sub_0804A644(p, 0x35, p->x40, gUnk_03000386, gUnk_080B5F80);
}
