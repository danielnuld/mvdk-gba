#include "global.h"

struct Slot {
    u8 x0, x1, x2;
    u8 flags;
    u8 x4, x5, x6, x7;
};

struct Big {
    u8 pad[0x10];
    struct Slot a[0x30];
    struct Slot c[0x30];
    struct Slot d[0x40];
};

extern struct Big *gUnk_08078900;
extern u8 *gUnk_080788F4;

s8 sub_0800F76C(u8, u8);

#define TAIL                \
    if (r == -1)            \
        return 0;           \
    if (r == 0)             \
        return c == 0;      \
    return r >= c;

u8 sub_0800FB28(u8 a, u8 b, u8 c, u8 *out)
{
    struct Big *p = (struct Big *)((u8 *)gUnk_08078900 + *gUnk_080788F4 * 0x37C);

    *out = 0;
    if (a == 0) {
        s32 r;
        if (c > 7)
            c = 7;
        if (b > 5)
            b = 5;
        if (p->a[b * 8 + c].flags & 0x80) {
            if (c == 6) {
                *out = p->a[b * 8 + c].flags & 7;
                if (*out > 5)
                    *out = 0x46;
                if (p->a[b * 8 + c].flags & 0x40)
                    *out |= 0x80;
            } else if (c == 7) {
                *out = p->a[b * 8 + c].flags & 7;
                if (*out > 5)
                    *out = 0x46;
                if (p->a[b * 8 + c].flags & 0x40)
                    *out |= 0x80;
            } else {
                *out = p->a[b * 8 + c].x0;
                *out += p->a[b * 8 + c].x1 * 2;
                *out += p->a[b * 8 + c].x2 * 4;
                if (*out == 7)
                    *out |= 0x40;
                if (p->a[b * 8 + c].flags & 0x40)
                    *out |= 0x80;
            }
            return 1;
        }
        r = sub_0800F76C(0, b);
        TAIL
    } else if (a == 1) {
        s32 r;
        if (c > 6)
            c = 6;
        if (b > 5)
            b = 5;
        if (p->c[b * 8 + c].flags & 0x80) {
            if (c == 6) {
                *out = p->c[b * 8 + c].flags & 7;
                if (*out > 5)
                    *out = 0x46;
            } else {
                *out = p->c[b * 8 + c].x0;
                *out += p->c[b * 8 + c].x1 * 2;
                *out += p->c[b * 8 + c].x2 * 4;
                if (*out == 7)
                    *out |= 0x40;
            }
            if (p->c[b * 8 + c].flags & 0x40)
                *out |= 0x80;
            return 1;
        }
        r = sub_0800F76C(1, b);
        TAIL
    }
    *out = 0;
    return 1;
}
