#include "global.h"

extern u8 gUnk_03000280[];
extern u8 gUnk_0807DC8C[];

s32 sub_08031944(u32 *p)
{
    if (*(u32 *)gUnk_03000280 == 0) {
        return 0;
    }
    if (p != 0 && **(u32 **)gUnk_0807DC8C == *p) {
        return 2;
    }
    return 1;
}
