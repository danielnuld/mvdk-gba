#include "obj18.h"

extern u32 gUnk_03001A1C;

void sub_08038DF4(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void sub_0804A4E0(struct Player *p);
void sub_0804A580(struct Player *p, s32 a);
void sub_08071E14(u32 a);

u32 sub_08063CAC(struct Player *o)
{
    struct Player *p = o;
    s16 *hb;

    ((struct AnimEntry *)o->xA0)->x30(o);
    if (gUnk_030006E0->x2C != 0)
        gUnk_030006E0->x2C--;
    gUnk_030006E0->x2E++;
    if (gUnk_030006E0->x3C <= 0xE) {
        gUnk_030006E0->x3C++;
    } else if (gUnk_030006E0->x3C == 0xF) {
        gUnk_030006E0->x3C++;
        sub_08038DF4(0xFF, 0x20, 0, 0x110, 0x128, 0);
    }
    if (!(gUnk_03001A1C & 0x1000))
        o->x54 = (o->x54 + 1) & 0x7FFF;
    sub_0804A4E0(o);
    if (!(gUnk_03001A1C & 0x1000)) {
        sub_0804A580(p, 0);
    } else {
        sub_08071E14(0x8A);
        o->x32 = 0;
        o->x30 = 0;
    }
    hb = (s16 *)o->hitbox;
    o->boxLeft = o->x + hb[2];
    o->boxRight = o->x + hb[3];
    o->boxTop = o->y + hb[0];
    o->boxBottom = o->y + hb[1];
}
