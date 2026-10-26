#include "global.h"

extern u32 *gUnk_03000924;
s32 sub_08001DBC();

u32 sub_08005914(s32 a, s32 b)
{
    u32 v = *(u32 *)((u8 *)gUnk_03000924 + a * 0x78 + b * 4);
    if (v & 0x8000) {
        if (sub_08001DBC(0, 0, 0, (u8)(v - 1)) == 0)
            return 0;
    }
    return 1;
}
