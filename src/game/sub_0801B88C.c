#include "global.h"

extern u16 gUnk_030000AA;
extern u8 gUnk_030000A9;
extern u8 gUnk_030000A8;

void sub_0801B88C(void)
{
    *(volatile u16 *)0x04000050 = 0xF51;
    *(volatile u16 *)0x04000052 = ((0xF - gUnk_030000AA) << 8) | gUnk_030000AA;
    if (gUnk_030000A9 != 0) {
        gUnk_030000A9--;
    } else {
        gUnk_030000A9 = 3;
        if (gUnk_030000A8 == 1) {
            gUnk_030000AA--;
            if (gUnk_030000AA == 0) {
                gUnk_030000A8 = 0;
                gUnk_030000AA = 0;
            }
        } else if (gUnk_030000A8 == 0) {
            gUnk_030000AA++;
            if (gUnk_030000AA > 10) {
                gUnk_030000AA = 11;
                gUnk_030000A8 = 2;
            }
        } else {
            gUnk_030000A8 = 1;
        }
    }
}
