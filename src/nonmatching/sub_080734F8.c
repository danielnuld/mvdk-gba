/* NONMATCHING: logic complete; gcse PRE hoists the outer `i + 1` above the inner clear loop ("PRE/HOIST: end of bb 1" in -dG), so i is bumped before the clear and gets r4 instead of r5; the ROM increments at the loop end. do/while, s32 j, a separate counter for the 7..0 loop, &p->t[i] and an inline clear all get the same hoist */
#include "../lib2/mus.h"

void sub_080735D0(struct Mus *);

void sub_080734F8(struct Mus *p, struct Hdr *h)
{
    s32 i;
    u32 j;

    p->x4F2 = 0xFFFF;
    p->x00 = h;
    for (i = 0; i < 16; i++) {
        struct Trk *t = (struct Trk *)((u8 *)p + i * 0x4C + 4);
        u8 *c = (u8 *)t;
        u8 *q = (u8 *)p->x00 + i * 2 + 0x244;

        for (j = 0; j < 0x4C; j++)
            c[j] = 0;
        t->x2E = q[0];
        t->x2D = q[1];
        t->x44 = 0;
        t->x45 = 0;
    }
    for (i = 7; i >= 0; i--)
        p->a[i] = 0;
    i = 8;
    if (p->x4FB > 7)
        p->x4FB = i;
    p->x4FA = p->x00->x38;
    if (p->x4FA > 0xF)
        p->x4FA = 0x10;
    p->x4E8 = 0;
    p->x4EE = 0;
    sub_080735D0(p);
    p->x4F2 = 0xFFFF;
}
