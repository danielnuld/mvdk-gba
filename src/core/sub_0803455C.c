#include "global.h"

void sub_0803455C(u32 *src, u16 *dst)
{
    u8 *p = (u8 *)(src + 1);
    u32 n = *src >> 8;
    u32 i = 0;
    u32 acc;
    u8 h;
    u8 len;

    while (i < n) {
        h = *p++;
        if (h & 0x80) {
            u8 v;
            len = (h & 0x7F) + 3;
            v = *p++;
            for (; len != 0; len--, i++) {
                if (i & 1) {
                    acc |= v << 8;
                    *dst++ = acc;
                    acc = 0;
                } else {
                    acc = v;
                }
            }
        } else {
            len = h + 1;
            for (; len != 0; len--, i++) {
                if (i & 1) {
                    acc |= *p << 8;
                    p++;
                    *dst++ = acc;
                    acc = 0;
                } else {
                    acc = *p++;
                }
            }
        }
    }
    if (i & 1)
        *dst = acc;
}
