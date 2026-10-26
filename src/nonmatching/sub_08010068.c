/* NONMATCHING: not compiled to a match; same body as sub_0800FE2C but the slot comes in as a parameter (ROM: slot r0, five arguments, out on the stack) */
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
    struct Slot d[0x10];
};

extern struct Big *gUnk_08078900;

u8 sub_08010068(u8 slot, u8 a, u8 b, u8 c, u8 *out)
{
    struct Big *p = (struct Big *)((u8 *)gUnk_08078900 + slot * 0x37C);

    *out = 0;
    if (a == 0) {
        struct Slot *q;
        u32 f;
        if (c > 7)
            c = 7;
        if (b > 5)
            b = 5;
        q = &p->a[b * 8 + c];
        if (!(q->flags & 0x80))
            return 0;
        if (c == 6) {
            struct Slot *s = &p->a[b * 8 + 6];
            *out = s->flags & 7;
            if (*out > 5)
                *out = 0x46;
            f = s->flags;
        } else if (c == 7) {
            struct Slot *s = &p->a[b * 8 + 7];
            *out = s->flags & 7;
            if (*out > 5)
                *out = 0x46;
            f = s->flags;
        } else {
            *out = q->x0;
            *out += q->x1 * 2;
            *out += q->x2 * 4;
            if (*out == 7)
                *out |= 0x40;
            f = q->flags;
        }
        if (f & 0x40)
            *out |= 0x80;
        return 1;
    } else if (a == 4) {
        u32 f = p->d[0].flags;
        if (!(f & 0x80))
            return 0;
        if (f & 0x40)
            *out = 0xC0;
        return 1;
    } else if (a == 1) {
        struct Slot *q;
        if (c > 6)
            c = 6;
        if (b > 5)
            b = 5;
        q = &p->c[b * 8 + c];
        if (!(q->flags & 0x80))
            return 0;
        if (c == 6) {
            *out = p->c[b * 8 + 6].flags & 7;
            if (*out > 5)
                *out = 0x46;
        } else {
            *out = q->x0;
            *out += q->x1 * 2;
            *out += q->x2 * 4;
            if (*out == 7)
                *out |= 0x40;
        }
        if (p->c[b * 8 + c].flags & 0x40)
            *out |= 0x80;
        return 1;
    } else if (a == 5) {
        u32 f = p->d[1].flags;
        if (!(f & 0x80))
            return 0;
        if (f & 0x40)
            *out = 0xC0;
        return 1;
    } else if (a == 2) {
        struct Slot *q = &p->d[2 + b];
        if (!(q->flags & 0x80))
            return 0;
        *out = q->x0;
        *out += q->x1 * 2;
        *out += q->x2 * 4;
        if (*out == 7)
            *out |= 0x40;
        if (q->flags & 0x40)
            *out |= 0x80;
        return 1;
    } else if (a == 3) {
        struct Slot *q = &p->d[8 + b];
        if (!(q->flags & 0x80))
            return 0;
        *out = q->x0;
        *out += q->x1 * 2;
        *out += q->x2 * 4;
        if (*out == 7)
            *out |= 0x40;
        if (q->flags & 0x40)
            *out |= 0x80;
        return 1;
    }
    return 0;
}
