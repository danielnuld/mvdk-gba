#include "global.h"

extern u16 *gUnk_03000094;

u32 sub_08015238(u8 reset)
{
    u32 r;
    if (reset) {
        *gUnk_03000094 = 0xF;
        r = 1;
    } else {
        u16 *p = gUnk_03000094;
        if (*p == 0) {
            r = 1;
        } else {
            (*p)--;
            *(volatile u16 *)0x04000052 = *p | ((0xF - *p) << 8);
            r = 0;
        }
    }
    return r;
}
