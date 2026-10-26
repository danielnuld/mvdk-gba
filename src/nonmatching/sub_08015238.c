/* NONMATCHING: the second *gUnk_03000094 load is not CSE'd with the compare (extra ldrh); the ROM reuses the compared register */
#include "global.h"

extern u16 *gUnk_03000094;

u32 sub_08015238(u8 reset)
{
    u32 r;
    if (reset) {
        *gUnk_03000094 = 0xF;
        r = 1;
    } else {
        if (*gUnk_03000094 == 0) {
            r = 1;
        } else {
            u32 v = *gUnk_03000094 - 1;
            *gUnk_03000094 = v;
            *(volatile u16 *)0x04000052 = v | ((0xF - v) << 8);
            r = 0;
        }
    }
    return r;
}
