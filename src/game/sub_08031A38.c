#include "global.h"

extern u8 gUnk_03000280[];
extern u8 gUnk_0807DC8C[];
extern u8 gUnk_080769B8[];

u8 *sub_08031A38(u8 *p)
{
    if (p == 0) {
        if (*(u32 *)gUnk_03000280 == 0) {
            return gUnk_080769B8;
        }
        p = *(u8 **)gUnk_0807DC8C;
    }
    return p + 0xc;
}
