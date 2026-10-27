#include "global.h"

void sub_080340A0(u32 unused, void *src, void *dst, u32 ctrl)
{
    u32 n = ctrl & 0xFFFF;
    if (n) {
        u32 fill = ctrl & 0x1000000;
        u32 word = ctrl & 0x4000000;
        u16 *s16 = src;
        u16 *d16 = dst;
        u32 *s32 = src;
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
            do { s16++; } while (0);
            d16++;
            do { s32++; } while (0);
            do { d32++; } while (0);
        } while (--i != 0);
    }
}
