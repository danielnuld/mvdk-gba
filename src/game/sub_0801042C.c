#include "global.h"

u8 sub_0800FE2C(u8 a, u8 b, u8 c, u8 *d);

u32 sub_0801042C(u8 a, u8 b)
{
    u8 v;
    u8 i;

    if (a == 0) {
        for (i = 0; i < 8; i++) {
            if (!sub_0800FE2C(a, b, i, &v) || (v & 0xC0) != 0xC0)
                return 0;
        }
        return 1;
    }
    if (a == 4) {
        if (!sub_0800FE2C(4, 0, 0, &v) || (v & 0xC0) != 0xC0)
            return 0;
        return 1;
    }
    if (a == 1) {
        for (i = 0; i < 6; i++) {
            if (!sub_0800FE2C(a, b, i, &v) || (v & 0xC0) != 0xC0)
                return 0;
        }
        return 1;
    }
    if (a == 5) {
        if (!sub_0800FE2C(5, 0, 0, &v) || (v & 0xC0) != 0xC0)
            return 0;
        return 1;
    }
    if (a == 2) {
        if (!sub_0800FE2C(2, b, 0, &v) || (v & 0xC0) != 0xC0)
            return 0;
        return 1;
    }
    if (a == 3) {
        if (sub_0800FE2C(3, b, 0, &v) && (v & 0xC0) == 0xC0)
            return 1;
    }
    return 0;
}
