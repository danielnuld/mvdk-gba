#include "menu0802.h"

void sub_0802089C(void)
{
    gUnk_030000D4->timer++;
    if (gUnk_030000D4->x14 == 0x2b) {
        MENU_SETSTATE(4);
        sub_08071990(0xf7, 8, 0x10, 0x40, 0, 0x80, 0);
    }
}
