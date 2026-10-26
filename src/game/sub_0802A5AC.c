#include "global.h"

extern u8 gUnk_03000130;
extern u8 gUnk_03000131;
extern u8 gUnk_03000132;

void sub_0802A5AC(void)
{
    u8 n = 0;

    if (gUnk_03000130 == 1) {
        gUnk_03000131++;
        gUnk_03000132++;
        if (gUnk_03000131 > 8) {
            gUnk_03000131 = 8;
            n = 1;
        }
        if (gUnk_03000132 > 5) {
            gUnk_03000132 = 5;
            n++;
        }
        if (n == 2)
            gUnk_03000130 = n;
    } else if (gUnk_03000130 == 3) {
        gUnk_03000131--;
        gUnk_03000132--;
        if (gUnk_03000131 <= 3) {
            gUnk_03000131 = 4;
            n = 1;
        }
        if (gUnk_03000132 <= 1) {
            gUnk_03000132 = 2;
            n++;
        }
        if (n == 2)
            gUnk_03000130 = 0;
    }
}
