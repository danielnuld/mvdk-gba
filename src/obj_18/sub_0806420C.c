#include "obj18.h"

extern u8 gUnk_03001D54;

u8 sub_08064574(struct Player *o);
void sub_08038DF4(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);

void sub_0806420C(struct Player *o)
{
    u16 v;

    if (sub_08064574(o) == 0) {
        if (o->x54 == 6) {
            if (gUnk_030006E0->x30 != 0) {
                if ((gUnk_030006E0->x36 < gUnk_030006E0->x37 && gUnk_030006E0->x38 != 0)
                 || gUnk_03001D54 != 0 || gUnk_030006E0->x39 != 0) {
                    sub_08038DF4(0xFF, 0xC6, 0, (u16)(o->x >> 8), (u16)((o->y >> 8) + 0x18), 0);
                } else {
                    sub_08038DF4(0xFF, 0xC7, 0, (u16)(o->x >> 8), (u16)((o->y >> 8) + 8), 0);
                    gUnk_030006E0->x36 = 0;
                    gUnk_030006E0->x39 = 1;
                }
                gUnk_030006E0->x32++;
                if (gUnk_030006E0->x32 == gUnk_030006E0->x31)
                    gUnk_030006E0->x32 = 0;
                gUnk_030006E0->x30 = 0;
            } else {
                if ((gUnk_030006E0->x36 < gUnk_030006E0->x37 && gUnk_030006E0->x38 != 0)
                 || gUnk_03001D54 != 0 || gUnk_030006E0->x39 != 0) {
                    sub_08038DF4(0xFF, 0xC6, 0, (u16)((o->x >> 8) + 0x40), (u16)((o->y >> 8) + 0x18), 0);
                } else {
                    sub_08038DF4(0xFF, 0xC7, 0, (u16)((o->x >> 8) + 0x40), (u16)((o->y >> 8) + 8), 0);
                    gUnk_030006E0->x36 = 0;
                    gUnk_030006E0->x39 = 1;
                }
                gUnk_030006E0->x32++;
                if (gUnk_030006E0->x32 == gUnk_030006E0->x31)
                    gUnk_030006E0->x32 = 0;
                gUnk_030006E0->x30 = 1;
            }
            gUnk_030006E0->x36++;
            if (gUnk_030006E0->x36 > gUnk_030006E0->x37)
                gUnk_030006E0->x36 = 0;
        } else if (o->x0C & 1) {
            v = o->x54;
            sub_0804A748(&gUnk_030006E0->act[0], o, 4, o->x40 ^ 1, gUnk_030006E0->x11, gUnk_086641E8);
            o->x54 = v;
        }
    }
}
