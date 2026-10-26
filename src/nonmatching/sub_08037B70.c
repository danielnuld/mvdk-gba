/* NONMATCHING: init loop over the 3 pointer tables: ROM keeps i and 3 bases in regs (r8/sb/ip), ours strength-reduces */
#include "global.h"

struct G {
    u8 pad_00[0x14];
    s32 x14;
    u8 pad_18[0x10];
    u8 *x28;
    u8 *x2C;
    u8 *x30[2];
    u8 pad_38[8];
    u8 *x40[2];
    u8 pad_48[8];
    u8 *x50[2];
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
    u8 *c;
    u32 *p, *q;
    u32 off;
    REG_IME = 0;
    REG_IE &= 0xFF3F;
    REG_IME = 1;
    REG_RCNT = 0;
    *(volatile u32 *)0x04000128 = 0x2000;
    REG_SIOCNT |= 0x4003;
    zero = 0;
    CpuSet(&zero, &gUnk_030017A0, 0x05000048);
    gUnk_030017A0.x14 = -1;
    gUnk_030017A0.x28 = (u8 *)&gUnk_030017A0 + 0x60;
    gUnk_030017A0.x2C = (u8 *)&gUnk_030017A0 + 0x78;
    p = (u32 *)&gUnk_030017A0.x30;
    q = (u32 *)&gUnk_030017A0.x40;
    c = (u8 *)&gUnk_030017A0 + 0xC0;
    off = 0;
    for (i = 0; i < 2; i++) {
        *p++ = (u32)&gUnk_030017A0 + 0x90 + off;
        *q++ = (u32)&gUnk_030017A0 + 0xA8 + off;
        gUnk_030017A0.x50[i] = c;
        c += 0x48;
        off += 0x48;
    }
    REG_IME = 0;
    REG_IE |= 0x80;
    REG_IME = 1;
}
