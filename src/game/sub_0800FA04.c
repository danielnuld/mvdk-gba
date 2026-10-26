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

u8 sub_0800FA04(u8 a, u8 b, u8 c)
{
    struct Big *p = (struct Big *)((u8 *)gUnk_08078900 + *gUnk_080788F4 * 0x37C);

    if (a == 0) {
        s32 r;
        if (c > 7)
            c = 7;
        if (p->a[b * 8 + c].flags & 0x80)
            return 1;
        r = sub_0800F76C(0, b);
        TAIL
    } else if (a == 1) {
        s32 r;
        if (b == 0 && c == 0) {
            if (*((u8 *)p + 0x313) & 0x80)
                return 1;
        }
        if (p->c[b * 8 + c].flags & 0x80)
            return 1;
        r = sub_0800F76C(a, b);
        TAIL
    } else {
        u8 *q;
        if (a == 4)
            q = (u8 *)p + 0x18B;
        else if (a == 5)
            q = (u8 *)p + 0x2FB;
        else if (a == 2)
            q = (u8 *)((struct Slot *)p + b) + 0x323;
        else if (a == 3)
            q = (u8 *)((struct Slot *)p + b) + 0x353;
        else
            return 0;
        if (!(*q & 0x80))
            return 0;
        return 1;
    }
}
