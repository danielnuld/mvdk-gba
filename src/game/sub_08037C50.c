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
    u32 st = *sio;
    struct G *g;
    u32 v;
    u32 r1;
    u32 c;
    u32 h;
    u32 w;
    s32 sw = gUnk_030017A0.x01;

    g = &gUnk_030017A0;
    switch (sw) {
    case 0:
        if (!(u8)(st & 0x30)) {
            u8 m = st & 0x88;
            if (m != 8)
                goto end;
            if ((u8)(st & 4) == 0 && g->x14 == -1) {
                REG_IME = 0;
                REG_IE &= 0xFF7F;
                REG_IE |= 0x40;
                REG_IME = 1;
                { volatile s8 *bp = (volatile s8 *)sio + 1; *bp = *bp & -0x41; }
                *(volatile u16 *)0x04000202 = 0xC0;
                *(volatile u32 *)0x0400010C = 0xB1FC;
                g->x00 = m;
            }
        }
        gUnk_030017A0.x01 = 1;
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
    c = gUnk_030017A0.x03;
    h = gUnk_030017A0.x02 << 8;
    g = &gUnk_030017A0;
    if (g->x00 == 8)
        w = 0x80 | c | h;
    else
        w = c | h;
    v = w;
    if (gUnk_030017A0.x09)
        v |= 0x1000;
    r1 = (gUnk_030017A0.x0A >> 3) << 15;
    return ((st << 26) >> 30) > 1 ? 0x2000 | v | r1 : v | r1;
}
