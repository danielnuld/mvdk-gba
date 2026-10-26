#include "global.h"

struct E {
    u8 a[0x18];
    u8 b[0x18];
    u8 c[0x18];
};
struct G {
    u8 pad_00[0x14];
    s32 x14;
    u8 pad_18[0x10];
    u8 *x28;
    u8 *x2C;
    u8 *x30[4];
    u8 *x40[4];
    u8 *x50[4];
    u8 x60[0x18];
    u8 x78[0x18];
    struct E e[2];
};
extern struct G gUnk_030017A0;
void CpuSet(void *, void *, u32);

#define REG_IME (*(volatile u16 *)0x04000208)
#define REG_IE (*(volatile u16 *)0x04000200)
#define REG_RCNT (*(volatile u16 *)0x04000134)
#define REG_SIOCNT (*(volatile u16 *)0x04000128)

void sub_08037B70(void)
{
    u32 zero;
    s32 i;
    REG_IME = 0;
    REG_IE &= 0xFF3F;
    REG_IME = 1;
    REG_RCNT = 0;
    *(volatile u32 *)0x04000128 = 0x2000;
    REG_SIOCNT |= 0x4003;
    zero = 0;
    CpuSet(&zero, &gUnk_030017A0, 0x05000048);
    gUnk_030017A0.x14 = -1;
    gUnk_030017A0.x28 = gUnk_030017A0.x60;
    gUnk_030017A0.x2C = gUnk_030017A0.x78;
    for (i = 0; i < 2; i++) {
        gUnk_030017A0.x30[i] = gUnk_030017A0.e[i].a;
        gUnk_030017A0.x40[i] = gUnk_030017A0.e[i].b;
        gUnk_030017A0.x50[i] = gUnk_030017A0.e[i].c;
    }
    REG_IME = 0;
    REG_IE |= 0x80;
    REG_IME = 1;
}
