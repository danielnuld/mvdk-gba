/* NONMATCHING: one swapped pair: the ROM copies i = n (adds r5, r0) after the pointer copies; ours right after s16.
 * Declaration order s16, d16, i, s32, d32 fixed the register swap. Tried: all 120 declaration orders, all assignment
 * orders (separate decls), increment orders, n itself as the counter. */
#include "global.h"

void sub_080340A0(u32 unused, void *src, void *dst, u32 ctrl)
{
    u32 n = ctrl & 0xFFFF;
    if (n) {
        u32 fill = ctrl & 0x1000000;
        u32 word = ctrl & 0x4000000;
        u16 *s16 = src;
        u16 *d16 = dst;
        u32 i = n;
        u32 *s32 = src;
        u32 *d32 = dst;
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
