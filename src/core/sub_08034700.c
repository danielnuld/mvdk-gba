#include "global.h"

void sub_08034700(u32 *src, u8 *out)
{
    u8 *s = (u8 *)(src + 1);
    u8 *dst = out;
    u8 *base = dst;
    u32 n = 0;
    u32 size = *src >> 8;
    while (n < size) {
        u8 flags = *s++;
        u8 bit;

        for (bit = 0x80; bit != 0 && n < size; bit >>= 1) {
            if (flags & bit) {
                u32 b0 = *s++;
                u32 len = b0 >> 4;
                u32 off = *s++ | ((b0 & 0xF) << 8);
                u8 *from = dst + n - (off + 1);
                u32 end = n;

                end += 3 + len;
                for (; n < end; n++)
                    base[n] = *from++;
            } else {
                base[n] = *s++;
                n++;
            }
        }
    }
}
