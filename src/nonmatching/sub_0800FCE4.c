/* NONMATCHING: not compiled to a match; the logic follows the ROM (tests whether slot (a, b, c) is a full one) */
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

    if (gUnk_03000BB4 != 0)
        return 0;
    if (a == 0) {
        struct Slot *q;
        u8 v;
        if (c > 7)
            c = 7;
        if (b > 5)
            b = 5;
        q = &p->a[b * 8 + c];
        if (!(q->flags & 0x80))
            return 0;
        if (c == 6) {
            struct Slot *s = &p->a[b * 8 + 6];
            if ((s->flags & 7) <= 5)
                return 0;
            return (s->flags & 0x40) != 0;
        }
        if (c == 7) {
            struct Slot *s = &p->a[b * 8 + 7];
            if ((s->flags & 7) <= 5)
                return 0;
            return (s->flags & 0x40) != 0;
        }
        v = q->x1 * 2 + q->x0;
        v = v + q->x2 * 4;
        if (v <= 6)
            return 0;
        return (q->flags & 0x40) != 0;
    } else if (a == 4) {
        return 0;
    } else if (a == 1) {
        struct Slot *q;
        u8 v;
        if (c > 6)
            c = 6;
        if (b > 5)
            b = 5;
        q = &p->c[b * 8 + c];
        if (!(q->flags & 0x80))
            return 0;
        if (c == 6) {
            if ((p->c[b * 8 + 6].flags & 7) <= 5)
                return 0;
        } else {
            v = q->x1 * 2 + q->x0;
            v = v + q->x2 * 4;
            if (v <= 6)
                return 0;
        }
        return (p->c[b * 8 + c].flags & 0x40) != 0;
    }
    return 0;
}
