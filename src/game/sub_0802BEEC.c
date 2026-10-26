#include "global.h"

struct Unk0C90 {
    void *x00;
    void *x04;
    u16 x08;
    u16 x0A;
};

extern struct Unk0C90 gUnk_03000C90;
void CpuSet(const void *src, void *dst, u32 control);

void sub_0802BEEC(void *a)
{
    CpuSet(a, (void *)0x04000010, 8);
    if (gUnk_03000C90.x08 < 3 && gUnk_03000C90.x0A != 0) {
        CpuSet(gUnk_03000C90.x04, gUnk_03000C90.x00, 1);
    }
}
