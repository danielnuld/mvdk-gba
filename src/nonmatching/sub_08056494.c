/* NONMATCHING: 8 diff lines left: the struct pointer-pointer pp gets r2 (global alloc preference: *pp is loaded into r2
 * where pp dies), the ROM r0. Round 7: r/t fixed by raising l and b's priority with do { } while (0) around their
 * simple-path assignments (34 -> 8). A pointer value w set in each branch (`ldr r0,=sym; ldr rX,[r0]` cross-jumped)
 * gives the ROM's join shape but w then outranks q and r goes to r8 (52+ lines in every wrap combination).
 * Earlier: 'r = l = o->x00' (not l = r) and declaration order searches got it from 74 to 34 diff lines.
 * Round 8: pp takes r2 through global.c set_preference ((set *pp (mem pp)) where pp dies; *pp is local-alloc'd to r2
 * first). The ROM's r0 needs *pp to be a global pseudo (or r2 busy over pp's life). Tried: an s = *pp local (block or
 * function scope, with do { } while (0)), pp[0], do { } while (0) around q: no change.
 * Round 12: `asm("" :: "r"(pp))` after *pp (pp gets r0 but *pp goes to r3/r4: 58-76), address-taken label after
 * s = *pp (8-76), `asm("" :: "r"(s))`: no gain. */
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
    do { l = o->x00; } while (0);
    r = l;
    t = o->x02;
    do { b = t; } while (0);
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
