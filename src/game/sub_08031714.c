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

void sub_08031408(u32 *e);

void sub_08031714(void)
{
    s32 i;
    for (i = 0; i < gUnk_03000210.x60; i++)
        sub_08031408(&gUnk_03000210.x6C[i]);
}
