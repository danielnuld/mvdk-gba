#include "global.h"

struct Ent {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
};

extern struct Ent *gUnk_0300007C;

void sub_080194E4(s8 a, s32 k, s8 b, u8 m, u8 flag);

void sub_08019630(u8 n, s8 k)
{
    u8 i;
    if (k <= 5) {
        for (i = 0; i < (s8)n; i++) { sub_080194E4(i, k, n, gUnk_0300007C[i].x01, gUnk_0300007C[i].x00); }
        sub_080194E4(i, k, n, gUnk_0300007C[i].x01, gUnk_0300007C[i].x00);
        i++;
        while (i <= 7) { sub_080194E4(i, k, n, gUnk_0300007C[i].x01, gUnk_0300007C[i].x00); i++; }
    }
}
