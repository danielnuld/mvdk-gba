#include "global.h"

struct Unk08032E24 {
    u8 pad_00[0xC];
    s32 x0C[13];
    s32 x40[13];
};

extern u8 *gUnk_03000E70[];

s32 sub_08034790(void *, s32, u32);

u32 sub_08032E24(struct Unk08032E24 *a, s32 start, s32 end)
{
    u8 *base = (u8 *)a;
    u32 mask = 0;
    s32 i;

    for (i = start; i < end; i++) {
        s32 v = a->x0C[i];
        if (v > 0) {
            mask |= 1 << i;
            gUnk_03000E70[i] = base + v;
            sub_08034790(base + v + 0x28, a->x40[i], 1);
        }
    }
    return mask;
}
