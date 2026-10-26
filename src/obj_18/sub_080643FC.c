#include "obj18.h"

extern s16 gUnk_030012E4;

void sub_08038DF4(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_080643FC(struct Player *o)
{
    o->x5C = 0x100000;
    if (o->x04 == 0xD) {
        if (o->x0C & 1)
            sub_0804A748(&gUnk_030006E0->act[0], o, 0xE, o->x40, gUnk_030006E0->x11, gUnk_086641E8);
    } else if ((s8)o->x34 == 3 && o->y >> 8 > 0x67) {
        gUnk_030006E0->x37 = 6;
        gUnk_030006E0->x34 -= 0x5A;
        sub_0804A748(&gUnk_030006E0->act[0], o, 0xF, o->x40, gUnk_030006E0->x11, gUnk_086641E8);
        o->y = 0x5800;
        sub_08071990(0xF9, 8, 0x10, 0x40, 0, 0x80, 0);
    } else if ((s8)o->x34 == 2 && o->y >> 8 > 0xC7) {
        gUnk_030006E0->x37 = 9;
        gUnk_030006E0->x34 -= 0x5A;
        sub_0804A748(&gUnk_030006E0->act[0], o, 0xF, o->x40, gUnk_030006E0->x11, gUnk_086641E8);
        o->y = 0xB800;
        sub_08071990(0xF9, 8, 0x10, 0x40, 0, 0x80, 0);
    } else if (o->y >> 8 >= gUnk_030012E4 - 0x38) {
        sub_08038DF4(0xFF, 0x1A, 0, 0x100, 0x140, 0);
        sub_08038DF4(0xFF, 0x1B, 0, 0x110, 0x140, 0);
        sub_08038DF4(0xFF, 0x1C, 0, 0x120, 0x140, 0);
        sub_0804A748(&gUnk_030006E0->act[0], o, 0x10, o->x40, gUnk_030006E0->x11, gUnk_086641E8);
    }
}
