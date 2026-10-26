/* NONMATCHING: 2 lines. With g = &gUnk_030017A0 set after sum = 0 and used for everything, and a block-scoped
 * h = &gUnk_030017A0 for the x28/x00 block, only h differs: the ROM copies g (adds r2, r4, #0), ours reloads the
 * pool (ldr r2, =gUnk_030017A0). gcse does not PRE the (mem/u .LC0) load: the CpuSet call after g's set kills it.
 * Tried: h = g (CSE folds h into r4), h at function scope set at the top / before / after the loop, after-loop
 * accesses through g, gUnk_030017A0 or h. */
#include "global.h"

struct Save {
    u8 x00;
    u8 x01;
    u16 x02;
};
struct G {
    u8 x00;
    u8 pad_01;
    u8 x02;
    u8 x03;
    u8 pad_04[4];
    u8 x08;
    u8 pad_09[2];
    u8 x0B;
    u8 pad_0C[8];
    s32 x14;
    u8 pad_18[0x10];
    struct Save *x28;
};
extern struct G gUnk_030017A0;
void CpuSet(void *, void *, u32);

void sub_08037D7C(void *src)
{
    u32 sum;
    u32 i;
    u16 *p;
    struct G *g;
    sum = 0;
    g = &gUnk_030017A0;
    g->x28->x00 = g->x0B;
    g->x28->x01 = g->x02 ^ g->x03;
    g->x28->x02 = 0;
    CpuSet(src, (u8 *)g->x28 + 4, 0x04000004);
    for (i = 0, p = (u16 *)g->x28; i < 10; i++)
        sum += *p++;
    {
        struct G *h = &gUnk_030017A0;
        h->x28->x02 = ~sum - 0xC;
        if (h->x00 != 0)
            *(volatile u16 *)0x0400010E = 0;
    }
    g->x14 = -1;
    if (g->x00 != 0 && g->x08 != 0)
        *(volatile u16 *)0x0400010E = 0xC0;
}
