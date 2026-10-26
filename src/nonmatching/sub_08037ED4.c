/* NONMATCHING: logic matches; ROM keeps separate induction vars (i, 4*i, m ptr) and one SIO base reg, ours strength-reduces differently */
#include "global.h"

struct G {
    u8 x00;
    u8 pad_01[3];
    u8 x04[2];
    u8 pad_06[3];
    u8 x09;
    u8 pad_0A[10];
    s32 x14;
    s32 x18[2];
    u8 pad_20[8];
    u16 *x28;
    u16 *x2C;
    u16 *x30[2];
    u8 pad_38[8];
    u16 *x40[2];
};
struct M {
    u32 w[2];
};
extern struct G gUnk_030017A0;
#define SIOB ((volatile u16 *)0x04000128)


void sub_08037ED4(void)
{
    struct M m = *(volatile struct M *)0x04000120;
    s32 i;

    gUnk_030017A0.x09 = (*(volatile u32 *)SIOB << 25) >> 31;
    if (gUnk_030017A0.x14 == -1) {
        u16 *t;
        SIOB[1] = -1;
        t = gUnk_030017A0.x2C;
        gUnk_030017A0.x2C = gUnk_030017A0.x28;
        gUnk_030017A0.x28 = t;
    } else if (gUnk_030017A0.x14 >= 0) {
        SIOB[1] = gUnk_030017A0.x2C[gUnk_030017A0.x14];
    }
    if (gUnk_030017A0.x14 <= 10)
        gUnk_030017A0.x14++;
    for (i = 0; i < 2; i++) {
        u16 v = ((u16 *)&m)[i];
        if (v == 0xFEFE && gUnk_030017A0.x18[i] > 9) {
            gUnk_030017A0.x18[i] = -1;
        } else {
            s32 n = gUnk_030017A0.x18[i];
            u16 *t = gUnk_030017A0.x30[i];
            t[n] = ((u16 *)&m)[i];
            if (n == 9) {
                u16 *u = gUnk_030017A0.x40[i];
                gUnk_030017A0.x40[i] = t;
                gUnk_030017A0.x30[i] = u;
                gUnk_030017A0.x04[i] = 1;
            }
        }
        if (gUnk_030017A0.x18[i] <= 10)
            gUnk_030017A0.x18[i]++;
    }
    if (gUnk_030017A0.x00 == 8) {
        *(volatile u16 *)0x0400010E = 0;
        SIOB[0] |= 0x80;
        *(volatile u16 *)0x0400010E = 0xC0;
    }
}
