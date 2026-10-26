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

void sub_080311FC(u32 *e, s32 mode);

void sub_080316D0(s32 id)
{
    s32 i;
    if (gUnk_03000210.x6C != NULL) {
        for (i = 0; i < gUnk_03000210.x60; i++) {
            u32 *e = &gUnk_03000210.x6C[i];
            if (id < 0 || (*e >> 28) == id)
                sub_080311FC(e, 0);
        }
    }
}
