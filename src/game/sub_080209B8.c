#include "menu0802.h"

extern u16 *gUnk_0885C4C4[];

void sub_080064D4(s32 *pos, u16 *h, u16 *dst, s32 n);
void sub_080065F4(s32 *p, s32 w, s32 h, u16 *base, s32 unused, u16 val);
void sub_0807204C(u32 a, u32 b, u32 c);

void sub_080209B8(void)
{
    s32 pos[2];

    pos[0] = 8;
    pos[1] = 4;
    sub_080064D4(pos, gUnk_030000CC->hdr, gUnk_0885C4C4[16], 5);
    if (gUnk_030000D4->x14 > 0x77) {
        pos[0] = 8;
        pos[1] = 4;
        sub_080065F4(pos, gUnk_030000CC->hdr[0], gUnk_030000CC->hdr[1], gUnk_0885C4C4[16], 5, 0);
        gUnk_030000D0->x1 = 0;
        MENU_SETSTATE(6);
        sub_0807204C(0x2a, 0x80, 1);
    }
}
