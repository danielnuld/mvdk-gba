/* NONMATCHING: 4 diff lines (was 38): the per-track body as a static inline (own c/j locals) gives the ROM's registers. Left: gcse PRE still hoists the outer i + 1 above the inner clear loop (adds r5,#1 before it), and movs r5,#7 lands after movs r1,#0. Tried on top: &p->t[i], do/while(++i < 16), goto outer/inner loops (unrotated), a separate k for either loop, a q local, do { } while (0) around the call. */
#include "../lib2/mus.h"

void sub_080735D0(struct Mus *);

static inline void trk_init(struct Trk *t, u8 *q)
{
    u8 *c = (u8 *)t;
    u32 j;

    for (j = 0; j < 0x4C; j++)
        c[j] = 0;
    t->x2E = q[0];
    t->x2D = q[1];
    t->x44 = 0;
    t->x45 = 0;
}

void sub_080734F8(struct Mus *p, struct Hdr *h)
{
    s32 i;
    u32 j;

    p->x4F2 = 0xFFFF;
    p->x00 = h;
    for (i = 0; i < 16; i++)
        trk_init((struct Trk *)((u8 *)p + i * 0x4C + 4), (u8 *)p->x00 + i * 2 + 0x244);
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
