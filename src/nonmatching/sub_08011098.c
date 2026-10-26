/* NONMATCHING: register allocation / hoisting of invariants (p+0x313) differs, ~40 insns */
#include "global.h"

struct Cell {
    u16 v;
    u8 pad_02[5];
    u8 x07;
};

struct Ctx {
    u8 x00;
    u8 pad_01[3];
    u32 x04;
    u32 x08;
    struct Cell a[48];
    struct Cell b[48];
    u8 pad_30C[7];
    u8 x313;
    u8 pad_314[7];
    u8 x31B;
    u8 g1[6][8];
    u8 g2[6][8];
};

extern struct Ctx *gUnk_08078900;
extern u8 gUnk_03000058;
extern u8 gUnk_03000B50;

void sub_0800F84C(s32 a);
void sub_08014D08(void);
void sub_0802A164(void);

void sub_08011098(void)
{
    struct Ctx *c = gUnk_08078900 + gUnk_03000058;
    s16 i;
    s16 j;
    s32 k;

    c->x00 = 5;
    c->x04 = 0xF000FFEF;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++) {
            c->a[i * 8 + j].x07 = 0xC0;
            c->b[i * 8 + j].x07 = 0xC0;
        }
        c->g1[i][7] = 0xC0;
        c->g2[i][7] = 0xC0;
        c->g1[i][5] = 1;
        c->g1[i][6] = 1;
        c->g1[i][4] = 1;
        c->g2[i][5] = 1;
        c->g2[i][6] = 1;
        c->g2[i][4] = 1;
        k = i * 8 + j;
        c->a[k].x07 = 0xC6;
        k++;
        c->a[k].x07 = 0xC6;
        c->x313 = 0xC0;
        ((u8 *)c)[0x31B] = 0xC0;
    }
    sub_0800F84C(gUnk_03000058);
    sub_08014D08();
    if (gUnk_03000B50 == 1)
        sub_0802A164();
}
