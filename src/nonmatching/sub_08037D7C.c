/* NONMATCHING: ROM copies the global base (adds r2,r4,#0) for two accesses after the loop; ours reloads from pool and CSEs all to it */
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
    gUnk_030017A0.x28->x00 = gUnk_030017A0.x0B;
    gUnk_030017A0.x28->x01 = gUnk_030017A0.x02 ^ gUnk_030017A0.x03;
    gUnk_030017A0.x28->x02 = 0;
    CpuSet(src, (u8 *)gUnk_030017A0.x28 + 4, 0x04000004);
    for (i = 0, p = (u16 *)gUnk_030017A0.x28; i < 10; i++)
        sum += *p++;
    g = &gUnk_030017A0;
    {
        g->x28->x02 = ~sum - 0xC;
        if (g->x00 != 0)
            *(volatile u16 *)0x0400010E = 0;
    }
    gUnk_030017A0.x14 = -1;
    if (gUnk_030017A0.x00 != 0 && gUnk_030017A0.x08 != 0)
        *(volatile u16 *)0x0400010E = 0xC0;
}
