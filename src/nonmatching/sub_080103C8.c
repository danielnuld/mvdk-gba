/* NONMATCHING: a==4 arm re-emits "movs r2,#7" instead of jumping into the a==0 arm tail (cross-jump direction) */
#include "global.h"

u8 sub_0800FE2C(u8 a, u8 b, u8 c, u8 *out);

u8 sub_080103C8(u8 a, u8 b)
{
    u8 buf[4];

    if (a == 0) {
        if (sub_0800FE2C(0, b, 7, buf) != 0)
            return 1;
    } else if (a == 4) {
        b = 5;
        if (sub_0800FE2C(0, b, 7, buf) != 0)
            return 1;
    } else if (a == 1) {
        if (sub_0800FE2C(1, b, 6, buf) != 0)
            return 1;
    } else if (a == 5) {
        b = 5;
        if (sub_0800FE2C(1, b, 6, buf) != 0)
            return 1;
    } else if (a == 2) {
        if (sub_0800FE2C(2, b, 0, buf) != 0)
            return 1;
    } else if (a == 3) {
        if (sub_0800FE2C(3, b, 0, buf) != 0)
            return 1;
    }
    return 0;
}
