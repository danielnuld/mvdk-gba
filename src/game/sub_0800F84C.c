#include "global.h"

struct Big {
    u8 pad0[4];
    u32 x4;
    u8 x8;
    u8 x9;
    u8 pad1[0x31B - 0xA];
    u8 x31B;
};

extern struct Big *gUnk_08078900;

u8 sub_08010068(u8, u8, u8, u8, u8 *);

#define CHK(k, jj)                                \
    if (sub_08010068(a, k, i, jj, &buf)) {        \
        n2++;                                     \
        if ((buf & 0xC0) == 0xC0)                 \
            n1++;                                 \
    }

void sub_0800F84C(u8 a)
{
    struct Big *p = (struct Big *)((u8 *)gUnk_08078900 + a * 0x37C);
    s16 n1 = 0;
    s16 n2 = 0;
    s16 i;
    s16 j;
    u8 buf;

    for (i = 0; i <= 5; i++) {
        for (j = 0; j <= 5; j++) {
            CHK(0, j)
            CHK(1, j)
        }
        CHK(0, j)
        CHK(0, j + 1)
        CHK(1, j)
    }
    p->x8 = n1;
    p->x9 = n2;
    if (n1 == 0x5A && (p->x31B & 0x80))
        p->x4 |= 0x80000000;
}
