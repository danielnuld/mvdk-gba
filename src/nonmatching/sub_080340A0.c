/* NONMATCHING: pin-free form, one difference left: the counter copy (adds r5, r0, #0) comes before the sw/d32 copies (ROM: after them). Declaring i after d32 (ROM order) makes i outrank sw in global alloc (sw r5, i r4); declaring it earlier lengthens its life so sw gets r4 as in the ROM, but moves the copy */
#include "global.h"

void sub_080340A0(u32 unused, u16 * src, u16 * dst, u32 ctrl)
{
    u32 n = ctrl & 0xFFFF;
    if (n) {
        u32 fill = ctrl & 0x1000000;
        u32 word = ctrl & 0x4000000;
        u16 *sh = (void *)src;
        u32 i = n;
        u32 *sw = src;
        u32 *d32 = (void *)dst;
        do {
            if (fill) {
                if (word)
                    *d32 = *(u32 *)src;
                else
                    *dst = *(u16 *)src;
            } else {
                if (word)
                    *d32 = *sw;
                else
                    *dst = *sh;
            }
            sh++;
            dst++;
            sw++;
            d32++;
        } while (--i != 0);
    }
}
