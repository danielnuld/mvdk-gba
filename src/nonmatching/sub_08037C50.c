/* NONMATCHING: logic matches; register allocation (sio/st/g in r6/r5/r7) and ~0x40 mask constant differ */
#include "global.h"

struct G {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    u8 pad_04[5];
    u8 x09;
    u8 x0A;
    u8 x0B;
    u8 pad_0C[8];
    s32 x14;
};
extern struct G gUnk_030017A0;
u32 sub_08037DF0(void *);
void sub_08037D7C(void *);

#define REG_IME (*(volatile u16 *)0x04000208)
#define REG_IE (*(volatile u16 *)0x04000200)

u32 sub_08037C50(void *a, void *b)
{
    volatile u32 *sio = (volatile u32 *)0x04000128;
    struct G *g;
    u32 st = *sio;
    u32 v;
    u32 r1;

    g = &gUnk_030017A0;
    switch (gUnk_030017A0.x01) {
    case 0:
        if ((st & 0x30) == 0) {
            u32 m = st & 0x88;
            if (m != 8)
                goto end;
            if ((u8)(st & 4) == 0 && g->x14 == -1) {
                REG_IME = 0;
                REG_IE &= 0xFF7F;
                REG_IE |= 0x40;
                REG_IME = 1;
                { volatile u8 *bp = (volatile u8 *)sio + 1; *bp = *bp & -0x41; }
                *(volatile u16 *)0x04000202 = 0xC0;
                *(volatile u32 *)0x0400010C = 0xB1FC;
                g->x00 = m;
            }
        }
        g->x01 = 1;
    case 1:
        if (gUnk_030017A0.x02 != 0) {
            if (gUnk_030017A0.x0A <= 7)
                gUnk_030017A0.x0A++;
            else
                gUnk_030017A0.x01 = 2;
        } else {
            goto call;
        }
        goto call;
    case 2:
    call:
        sub_08037DF0(b);
        sub_08037D7C(a);
        break;
    default:
        break;
    }
end:
    gUnk_030017A0.x0B++;
    v = gUnk_030017A0.x02 << 8;
    if (gUnk_030017A0.x00 == 8)
        v = 0x80 | v | gUnk_030017A0.x03;
    else
        v = gUnk_030017A0.x03 | v;
    if (gUnk_030017A0.x09)
        v |= 0x1000;
    r1 = (gUnk_030017A0.x0A >> 3) << 15;
    if (((st >> 4) & 3) > 1)
        return 0x2000 | r1 | v;
    return v | r1;
}
