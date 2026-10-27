/* NONMATCHING: the -1 branch stores 0xFEFE to SIOMLT_SEND (the old draft stored -1). Loop now has the ROM shape (i in r8, i*4 giv in sb, i<<2 per iteration) but registers differ: ROM keeps a second &gUnk_030017A0 copy in sl and reloads 0xFEFE in the loop (ours hoists it into sl and shares it with the first store), and loads &G before the SIO base */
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

void sub_08037ED4(void)
{
    struct M m = *(volatile struct M *)0x04000120;
    s32 i;
    struct G *g;
    volatile u16 *sio = (volatile u16 *)0x04000128;

    gUnk_030017A0.x09 = (*(volatile u32 *)sio << 25) >> 31;
    g = &gUnk_030017A0;
    if (g->x14 == -1) {
        u16 *t;
        sio[1] = 0xFEFE;
        t = g->x2C;
        g->x2C = g->x28;
        g->x28 = t;
    } else if (g->x14 >= 0) {
        sio[1] = g->x2C[g->x14];
    }
    if (g->x14 <= 10)
        g->x14++;
    for (i = 0; i < 2; i++) {
        if (((u16 *)&m)[i] == 0xFEFE && g->x18[i] > 9) {
            g->x18[i] = -1;
        } else {
            s32 n = g->x18[i];
            u16 *t = g->x30[i];
            t[n] = ((u16 *)&m)[i];
            if (n == 9) {
                u16 *u = g->x40[i];
                g->x40[i] = t;
                g->x30[i] = u;
                g->x04[i] = 1;
            }
        }
        if (g->x18[i] <= 10)
            g->x18[i]++;
    }
    if (g->x00 == 8) {
        *(volatile u16 *)0x0400010E = 0;
        *(volatile u16 *)0x04000128 |= 0x80;
        *(volatile u16 *)0x0400010E = 0xC0;
    }
}
