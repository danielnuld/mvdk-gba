#include "menu0802.h"

extern u16 gKeysPressed;
extern u16 *gUnk_0885C4C4[];

void sub_080064D4(s32 *pos, u16 *h, u16 *dst, s32 n);
void sub_080065F4(s32 *p, s32 w, s32 h, u16 *base, s32 unused, u16 val);

void sub_08020A74(void)
{
    s32 pos[2];

    if (gKeysPressed & 1) {
        sub_08071990(0x4f, 8, 0x10, 0x40, 0, 0x80, 0);
        MENU_SETSTATE(7);
    } else if ((gUnk_030000D4->x14 & 7) == 0) {
        pos[0] = gUnk_030000D0->x1 * 9 + 4;
        pos[1] = 5;
        sub_080065F4(pos, gUnk_030000CC->hdr2[0], gUnk_030000CC->hdr2[1], gUnk_0885C4C4[16], 5, 0);
        sub_08071990(0x4e, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_030000D0->x1++;
        if (gUnk_030000D0->x1 == 3)
            gUnk_030000D0->x1 = 0;
        pos[0] = gUnk_030000D0->x1 * 9 + 4;
        sub_080064D4(pos, gUnk_030000CC->hdr2, gUnk_0885C4C4[16], 5);
        if (gUnk_030000D4->x14 > 0x634) {
            sub_08071990(0x4f, 8, 0x10, 0x40, 0, 0x80, 0);
            MENU_SETSTATE(7);
        }
    }
}
