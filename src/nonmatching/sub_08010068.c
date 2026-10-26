/* NONMATCHING: one instruction: in the a == 2 block the ROM makes the x2 offset 0x322 as `subs r5, #1` from the flags offset 0x323 still in r5 (post-reload move2add?); ours loads 0x322 from the pool. Everything else matches (direct p->a[b * 8 + c] accesses, no slot pointer; separate e/f arrays) */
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
    struct Slot d[2];
    struct Slot e[6];
    struct Slot f[5];
};

extern struct Big *gUnk_08078900;

u8 sub_08010068(u8 slot, u8 a, u8 b, u8 c, u8 *out)
{
    struct Big *p = (struct Big *)((u8 *)gUnk_08078900 + slot * 0x37C);

    *out = 0;
    if (a == 0) {
        if (c > 7)
            c = 7;
        if (b > 5)
            b = 5;
        if (!(p->a[b * 8 + c].flags & 0x80))
            return 0;
        if (c == 6) {
            *out = p->a[b * 8 + 6].flags & 7;
            if (*out > 5)
                *out = 0x46;
            if (p->a[b * 8 + 6].flags & 0x40)
                *out |= 0x80;
        } else if (c == 7) {
            *out = p->a[b * 8 + 7].flags & 7;
            if (*out > 5)
                *out = 0x46;
            if (p->a[b * 8 + 7].flags & 0x40)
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
    } else if (a == 4) {
        if (!(p->d[0].flags & 0x80))
            return 0;
        if (p->d[0].flags & 0x40)
            *out = 0xC0;
        return 1;
    } else if (a == 1) {
        if (c > 6)
            c = 6;
        if (b > 5)
            b = 5;
        if (!(p->c[b * 8 + c].flags & 0x80))
            return 0;
        if (c == 6) {
            *out = p->c[b * 8 + 6].flags & 7;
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
    } else if (a == 5) {
        if (!(p->d[1].flags & 0x80))
            return 0;
        if (p->d[1].flags & 0x40)
            *out = 0xC0;
        return 1;
    } else if (a == 2) {
        if (!(p->e[b].flags & 0x80))
            return 0;
        *out = p->e[b].x0;
        *out += p->e[b].x1 * 2;
        *out += p->e[b].x2 * 4;
        if (*out == 7)
            *out |= 0x40;
        if (p->e[b].flags & 0x40)
            *out |= 0x80;
        return 1;
    } else if (a == 3) {
        if (!(p->f[b].flags & 0x80))
            return 0;
        *out = p->f[b].x0;
        *out += p->f[b].x1 * 2;
        *out += p->f[b].x2 * 4;
        if (*out == 7)
            *out |= 0x40;
        if (p->f[b].flags & 0x40)
            *out |= 0x80;
        return 1;
    }
    return 0;
}
