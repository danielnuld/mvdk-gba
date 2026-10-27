#include "global.h"

void sub_08034608(u32 *src, u8 *dst_)
{
    u8 *p;
    u32 n;
    u32 i;
    u32 acc;
    u8 flags;
    u8 mask;
    u8 *d;
    u8 *dst;

    p = (u8 *)(src + 1);
    dst = dst_;
    d = dst;
    i = 0;
    n = *src >> 8;
    acc = 0;

    while (i < n) {
        flags = *p++;
        for (mask = 0x80; mask != 0 && i < n; mask >>= 1) {
            if (flags & mask) {
                u32 b0 = *p++;
                u32 cnt = b0 >> 4;
                u32 off = *p | ((b0 & 0xF) << 8);
                u32 s;
                u32 end;
                p++;
                {
                u32 base = (u32)d + i;
                off++;
                s = base - off;
                }
                { u32 t = i + 3; end = t + cnt; }
                for (; i < end; i++, s++) {
                    u32 v = *(u16 *)(s & ~1);
                    if (s & 1)
                        v >>= 8;
                    else
                        v &= 0xFF;
                    if (i & 1) {
                        acc |= v << 8;
                        ((u16 *)dst)[i >> 1] = acc;
                        acc = 0;
                    } else {
                        acc |= v;
                        ((u16 *)dst)[i >> 1] = acc;
                    }
                }
            } else {
                if (i & 1) {
                    acc |= *p << 8;
                    p++;
                    ((u16 *)dst)[i >> 1] = acc;
                    acc = 0;
                } else {
                    acc |= *p;
                    p++;
                    ((u16 *)dst)[i >> 1] = acc;
                }
                i++;
            }
        }
    }
}
