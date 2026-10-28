#include "global.h"

struct H {
    u32 a;
    u32 count;
    u8 pad[0x100];
    u32 tbl[1];
};

extern struct H *gUnk_08078210;
void sub_08034790();

u32 sub_08006968(u8 *p)
{
    u32 i;

    sub_08034790(p + *(s32 *)(p + 0x70), gUnk_08078210, 0);
    for (i = 0; i < gUnk_08078210->count; i++) {
        struct H *h = gUnk_08078210;
        u32 k1, k2, v, o = i * 4;
        u8 *a;

        k1 = 0x108;
        asm volatile("" : "+r"(k1));
        a = (u8 *)h + k1;
        asm("" :: "r"(k1));
        v = *(u32 *)(a + o);
        k2 = 0x108;
        asm volatile("" : "+r"(k2));
        v += k2;
        h->tbl[i] = (u32)h + v;
    }
    return (u32)gUnk_08078210;
}
