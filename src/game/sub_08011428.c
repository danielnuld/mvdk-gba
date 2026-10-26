#include "global.h"

extern u32 *gUnk_080788FC;
extern void *gUnk_080788F4;
extern u8 *gUnk_08078900;
extern u8 gUnk_03000066[];
extern u8 gUnk_03000B50;

void CpuSet(void *src, void *dst, u32 ctrl);
void sub_08029080(void);
void sub_0807220C(u32 a);
void sub_08010DEC(u8 *p);
void sub_0802F06C(void);
void sub_0802F1D4(void);
u8 sub_080111B4(u8 a);
void sub_0802A164(void);

void sub_08011428(s32 a)
{
    u32 saved = *gUnk_080788FC;
    volatile u16 zero;
    s16 i;

    zero = 0;
    CpuSet((void *)&zero, gUnk_080788F4, 0x01000542);
    sub_08029080();
    if (a == 0)
        *gUnk_080788FC = saved;
    sub_0807220C((*gUnk_080788FC << 26) >> 31);
    sub_08010DEC(gUnk_08078900);
    sub_08010DEC(gUnk_08078900 + 0x37C);
    sub_08010DEC(gUnk_08078900 + 0x6F8);
    sub_0802F06C();
    sub_0802F1D4();
    for (i = 0; i < 3; i++)
        gUnk_03000066[i] = sub_080111B4(i);
    if (gUnk_03000B50 == 1)
        sub_0802A164();
}
