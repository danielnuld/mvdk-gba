/* NONMATCHING: matches only with register asm("rN") pins (kept below); needs a pin-free form */
#include "global.h"

void sub_080340A0(u32 unused, void *src, void *dst, u32 ctrl)
{
    u32 n = ctrl & 0xFFFF;
    if (n) {
        u32 fill = ctrl & 0x1000000;
        u32 word = ctrl & 0x4000000;
        u16 *s16 = src;
        u16 *d16 = dst;
        register u32 *s32 asm("r4") = src;
        u32 *d32 = dst;
        u32 i = n;
        do {
            if (fill) {
                if (word)
                    *d32 = *(u32 *)src;
                else
                    *d16 = *(u16 *)src;
            } else {
                if (word)
                    *d32 = *s32;
                else
                    *d16 = *s16;
            }
            s16++;
            d16++;
            s32++;
            d32++;
        } while (--i != 0);
    }
}
