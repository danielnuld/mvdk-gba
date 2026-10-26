#include "menu0802.h"

void sub_08020E1C(void)
{
    if (gUnk_030000D0->x4 != 0 && gUnk_030000D0->x5 != 0) {
        if (gUnk_030000D0->x6 == 0) {
            gUnk_030000D0->x5--;
            gUnk_030000D0->x6 = 1;
        } else
            gUnk_030000D0->x6--;
    }
    if (gUnk_030000D4->x14 == 8)
        gUnk_030000D0->x7 = 0;
    if (gUnk_030000D4->x14 > 8) {
        if (gUnk_030000D0->x6 == 0) {
            gUnk_030000D0->x4--;
            gUnk_030000D0->x6 = 1;
        } else
            gUnk_030000D0->x6--;
    }
    if (gUnk_030000D4->x14 > 0xf) {
        MENU_SETSTATE(9);
    }
}
