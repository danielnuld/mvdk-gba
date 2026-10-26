#include "global.h"

struct H {
    u8 pad_00[0x60];
    s32 x60;
    s32 x64;
    s16 x68;
    s16 x6A;
    u32 *x6C;
};

extern struct H gUnk_03000210;

void *sub_08034854(u32 size);
void CpuSet(const void *src, void *dst, u32 control);

void sub_08031690(void)
{
    u32 zero;
    struct H *h;
    void *p = sub_08034854(0xA0);
    h = &gUnk_03000210;
    h->x6C = p;
    zero = 0;
    CpuSet(&zero, p, 0x05000028);
    h->x60 = 0;
    h->x64 = 0;
    h->x68 = 0xFFFF;
    h->x6A = 0;
}
