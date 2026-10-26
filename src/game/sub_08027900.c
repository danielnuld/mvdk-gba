#include "global.h"

struct Sel {
    u8 pad0[0x28];
    u16 x28;
    u8 x2A;
    u8 x2B;
};

extern u8 gUnk_03000BBC;
extern struct Sel *gUnk_030000F4;
extern void (*gUnk_03000C10)(void);

void sub_08029C20(void);
void sub_080088C4(void);
void sub_080331FC(void);
void CpuSet(const void *src, void *dst, u32 control);

void sub_08027900(void)
{
    s8 v = gUnk_03000BBC;
    u16 zero;
    s32 q;

    sub_08029C20();
    sub_080088C4();
    {
        u16 *z = &zero;
        *z = 0;
        CpuSet(&zero, &gUnk_030000F4->x2A, 0x01000001);
    }
    gUnk_030000F4->x2B = q = (v * 0x199A) >> 16;
    gUnk_030000F4->x2A = v - gUnk_030000F4->x2B * 10;
    if (gUnk_030000F4->x2A > 9) {
        gUnk_030000F4->x2A = 9;
    }
    gUnk_030000F4->x2B = q;
    gUnk_030000F4->x28++;
    gUnk_03000C10();
    sub_080331FC();
}
