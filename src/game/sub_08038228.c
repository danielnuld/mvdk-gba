#include "global.h"

extern struct { u32 x00; u8 pad[0x30]; u32 x34; u8 pad38[0xC]; s32 x44; } gUnk_030018C0;

u32 sub_08038228(u32 a)
{
    if (!(gUnk_030018C0.x00 & 0x1000)) {
        if (a == 1) {
            if (gUnk_030018C0.x34 > 1) return 1;
        } else if (a == 2) {
            if (gUnk_030018C0.x44 > 0) return 1;
        } else if (gUnk_030018C0.x34 != 0) return 1;
    }
    return 0;
}
