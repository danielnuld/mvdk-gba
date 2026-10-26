/* NONMATCHING: only register copies differ (b*8 is hoisted into r1 then copied to r3 in the ROM; ours computes it in r3) */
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

u8 sub_080103C8(u32, u8);

s32 sub_0800F76C(u8 a, u8 b)
{
    struct Big *p = (struct Big *)((u8 *)gUnk_08078900 + *gUnk_080788F4 * 0x37C);
    u8 i;

    if (a == 0) {
        if (b != 0 && !sub_080103C8(0, b - 1))
            return -1;
        i = 0;
        if (p->a[b * 8].flags & 0x80) {
            do {
                i++;
            } while (i <= 7 && (p->a[b * 8 + i].flags & 0x80));
        }

        return (s8)i;
    }
    if (a == 1) {
        if (b != 0 && !sub_080103C8(1, b - 1))
            return -1;
        i = 0;
        if (p->c[b * 8].flags & 0x80) {
            do {
                i++;
            } while (i <= 6 && (p->c[b * 8 + i].flags & 0x80));
        }

        return (s8)i;
    }
    return 0;
}
