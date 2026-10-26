/* NONMATCHING: registers only: r and t swap (ROM: r in r3 caller-saved around sub_08034238, t in r7), *pp's address in r2 instead of r0. 'r = l = o->x00' (not l = r) and declaration order searches got it from 74 to 34 diff lines.
 * Round 4 (.lreg): l 6 refs/55 insns, r 5/50, t 5/52, b 5/47; t gets the lowest priority (r3) here, the ROM gives it to r. Declaration orders and every simple-path assignment form: no change. */
#include "player.h"

struct Unk08056494 {
    u16 x00;
    u16 x02;
    u32 x04;
    u32 x08;
    u32 x0C;
};

struct Unk08056494b {
    u8 pad_00[0x10];
    s32 x10;
    s32 x14;
    u8 pad_18[0x4C];
    s16 *x64;
};

extern u8 gUnk_03001C34;
extern struct Unk08056494b *gUnk_03001998;
extern struct Unk08056494b *gUnk_03001960;
extern struct Unk08056494b *gUnk_030019AC;
extern s16 gUnk_030012A0;
extern s16 gUnk_03001710;
void sub_08034238(void);
void sub_0803425C(u32 a, u32 b, u32 c);
void sub_08033FAC(s16 x, s16 y);

void sub_08056494(struct Unk08056494 *o)
{
    struct Unk08056494b **pp;
    s32 l, r, t, b;
    gUnk_03001C34 = 0;
    if (o->x04 & 0x20)
        pp = &gUnk_03001998;
    else if (o->x04 & 0x10)
        pp = &gUnk_03001960;
    else if (o->x04 & 8)
        pp = &gUnk_030019AC;
    else
        goto simple;
    {
        s16 *q = (*pp)->x64;
        l = (((*pp)->x10 + q[2]) >> 7) + o->x00;
        r = (((*pp)->x10 + q[3]) >> 7) + o->x00;
        t = (((*pp)->x14 + q[0]) >> 7) + o->x02;
        b = (((*pp)->x14 + q[1]) >> 7) + o->x02;
    }
    goto done;
simple:
    r = l = o->x00;
    b = t = o->x02;
done:
    if (o->x04 & 4) {
        if (r - gUnk_030012A0 <= 0x1E0 && l - gUnk_030012A0 > 0
            && b - gUnk_03001710 <= 0x140 && b - gUnk_03001710 > 0)
            return;
    }
    if (o->x04 & 1) {
        gUnk_03001C34 = 1;
        sub_08034238();
        sub_0803425C((l + r) * 0x40 - 0x7800, (t + b) * 0x40 - 0x5000, o->x0C - o->x08);
    } else if (o->x04 & 2) {
        sub_08033FAC(((l + r) >> 1) - 0xF0, ((t + b) >> 1) - 0xA0);
    }
}
