#include "global.h"

extern u8 gUnk_03000150;
extern u8 gUnk_03000151;
extern u8 gUnk_03000154;
extern u8 gUnk_03000155;

void sub_0802B470(void)
{
    u8 n = 0;
    if (gUnk_03000150 == 1) {
        gUnk_03000154++;
        gUnk_03000155++;
        if ((s8)gUnk_03000154 > 8) {
            gUnk_03000154 = 8;
            n = 1;
        }
        if ((s8)gUnk_03000155 > 5) {
            gUnk_03000155 = 5;
            n++;
        }
        if (n == 2) {
            gUnk_03000150 = 2;
            gUnk_03000151 = 0;
        }
    } else if (gUnk_03000150 == 3) {
        gUnk_03000154--;
        gUnk_03000155--;
        if ((s8)gUnk_03000154 <= 3) {
            gUnk_03000154 = 4;
            n = 1;
        }
        if ((s8)gUnk_03000155 <= 1) {
            gUnk_03000155 = 2;
            n++;
        }
        if (n == 2)
            gUnk_03000150 = 0;
    }
}
