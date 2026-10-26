/* NONMATCHING: register allocation only (ROM keeps the digit in r4 across the loop and n in r8) */
#include "global.h"

extern u8 gUnk_030002A0[];

u8 *sub_08034030(u32 v, u8 *buf, u32 n)
{
    u32 i, j, h;
    if (buf == 0)
        buf = gUnk_030002A0;
    for (i = 0; i < n; ) {
        j = v % 10;
        buf[i] = j + '0';
        i++;
        v = v / 10;
    }
    i--;
    h = i >> 1;
    for (j = 0; j <= h; j++) {
        u8 t = buf[j];
        buf[j] = buf[i - j];
        buf[i - j] = t;
    }
    buf[i + 1] = 0;
    return buf;
}
