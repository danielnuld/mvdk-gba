#include "global.h"

extern u8 gUnk_030002A0[];

u8 *sub_08034030(u32 v, u8 *buf, u32 n)
{
    u32 i, j;
    if (buf == 0)
        buf = gUnk_030002A0;
    for (i = 0; i < n; ) {
        j = v % 10;
        buf[i] = j + '0';
        i++;
        v = v / 10;
    }
    i--;
    for (j = 0; j <= i >> 1; j++) {
        u8 t = buf[j];
        buf[j] = buf[i - j];
        buf[i - j] = t;
    }
    buf[i + 1] = 0;
    return buf;
}
