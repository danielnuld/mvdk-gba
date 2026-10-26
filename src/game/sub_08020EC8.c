#include "menu0802.h"

void sub_08020EC8(void)
{
    if (gUnk_030000D4->timer != 0)
        gUnk_030000D4->timer--;
    if (gUnk_030000D4->x14 > 0x3b) {
        MENU_SETSTATE(0xb);
    }
}
