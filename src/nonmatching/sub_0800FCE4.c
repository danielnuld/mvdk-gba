/* NONMATCHING: only register allocation differs: the ROM keeps a's zero-extension (r3) for all three tests (a==0/4/1) and a dead copy in r7; here CSE loses it at the a==1 test (r5/r3 swap for a/b)
 * Round 4: switch (a) { case 0/4/1 } gives exactly the ROM registers (temp r3 in every test, dead copy in r7) but a binary decision tree (cmp #1 first) for any case order or index cast; an empty a == 4 arm (else if (a == 4) {} else if (a == 1)) keeps the dead r7 copy but moves the temp to r6. */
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
};

extern struct Big *gUnk_08078900;
extern u8 *gUnk_080788F4;
extern s8 gUnk_03000BB4;

u8 sub_0800FCE4(u8 a, u8 b, u8 c)
{
    struct Big *p = (struct Big *)((u8 *)gUnk_08078900 + *gUnk_080788F4 * 0x37C);
    u8 v;

    if (gUnk_03000BB4 != 0)
        return 0;
    if (a == 0) {
        if (c > 7)
            c = 7;
        if (b > 5)
            b = 5;
        if (!(p->a[b * 8 + c].flags & 0x80))
            return 0;
        if (c == 6) {
            if ((p->a[b * 8 + 6].flags & 7) <= 5)
                return 0;
            if (p->a[b * 8 + 6].flags & 0x40)
                return 1;
            return 0;
        }
        if (c == 7) {
            if ((p->a[b * 8 + 7].flags & 7) <= 5)
                return 0;
            if (p->a[b * 8 + 7].flags & 0x40)
                return 1;
            return 0;
        }
        v = p->a[b * 8 + c].x1 * 2 + p->a[b * 8 + c].x0;
        v = v + p->a[b * 8 + c].x2 * 4;
        if (v <= 6)
            return 0;
        if (p->a[b * 8 + c].flags & 0x40)
            return 1;
        return 0;
    } else if (a == 4) {
        return 0;
    } else if (a == 1) {
        if (c > 6)
            c = 6;
        if (b > 5)
            b = 5;
        if (!(p->c[b * 8 + c].flags & 0x80))
            return 0;
        if (c == 6) {
            if ((p->c[b * 8 + 6].flags & 7) <= 5)
                return 0;
        } else {
            v = p->c[b * 8 + c].x0 + p->c[b * 8 + c].x1 * 2;
            v = v + p->c[b * 8 + c].x2 * 4;
            if (v <= 6)
                return 0;
        }
        if (p->c[b * 8 + c].flags & 0x40)
            return 1;
        return 0;
    }
    return 0;
}
