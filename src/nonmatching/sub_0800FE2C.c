/* NONMATCHING: fields read as p->x[i].f each time (CSE shares p+i*8 as in the ROM); left: in the a == 0 path the ROM keeps
   0x80 in r5 (set right after the flags load) and ORs *out with it in its own tail; ours cross-jumps into the shared tail */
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
    struct Slot g[6];
};

extern struct Big *gUnk_08078900;
extern u8 *gUnk_080788F4;

u8 sub_0800FE2C(u8 a, u8 b, u8 c, u8 *out)
{
    struct Big *p = (struct Big *)((u8 *)gUnk_08078900 + *gUnk_080788F4 * 0x37C);

    *out = 0;
    if (a == 0) {
        u32 f;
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
            f = p->a[b * 8 + 6].flags;
        } else if (c == 7) {
            *out = p->a[b * 8 + 7].flags & 7;
            if (*out > 5)
                *out = 0x46;
            f = p->a[b * 8 + 7].flags;
        } else {
            *out = p->a[b * 8 + c].x0;
            *out += p->a[b * 8 + c].x1 * 2;
            *out += p->a[b * 8 + c].x2 * 4;
            if (*out == 7)
                *out |= 0x40;
            f = p->a[b * 8 + c].flags;
        }
        if (f & 0x40)
            *out |= 0x80;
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
        if (!(p->g[b].flags & 0x80))
            return 0;
        *out = p->g[b].x0;
        *out += p->g[b].x1 * 2;
        *out += p->g[b].x2 * 4;
        if (*out == 7)
            *out |= 0x40;
        if (p->g[b].flags & 0x40)
            *out |= 0x80;
        return 1;
    }
    return 0;
}
