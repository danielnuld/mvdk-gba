/* NONMATCHING: 2 diff lines (was 38; 4 before round 8, j = 0 stored through the second loop fixed movs r1,#0 / movs r5,#7): the per-track body as a static inline (own c/j locals) gives the ROM's registers. Left: gcse PRE still hoists the outer i + 1 above the inner clear loop (adds r5,#1 before it; insn reg = i + 1 created in -dG). Tried on top: &p->t[i], do/while(++i < 16), goto outer/inner loops (unrotated), a separate k for either loop, a q local, do { } while (0) around the call; round 8: i = i + 1, &((struct Trk *)(p + 4))[i], a block-scoped t local (worse), do-while(0) in the inner loop. */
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
    j = 0;
    for (i = 7; i >= 0; i--)
        p->a[i] = j;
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
