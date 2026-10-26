#include "menu0802.h"

void sub_08020908(void)
{
    if (gUnk_030000D0->x4 <= 2) {
        if (gUnk_030000D0->x6 == 0) {
            gUnk_030000D0->x4++;
            gUnk_030000D0->x6 = 1;
        } else
            gUnk_030000D0->x6--;
    }
    if (gUnk_030000D4->x14 == 8)
        gUnk_030000D0->x7 = 1;
    if (gUnk_030000D4->x14 > 8 && gUnk_030000D0->x5 <= 2) {
        if (gUnk_030000D0->x6 == 0) {
            gUnk_030000D0->x5++;
            gUnk_030000D0->x6 = 1;
        } else
            gUnk_030000D0->x6--;
    }
    if (gUnk_030000D4->x14 == 0x10) {
        gUnk_030000D0->x6 = 1;
        MENU_SETSTATE(5);
    }
}
