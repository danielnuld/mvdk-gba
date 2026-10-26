#include "global.h"

u8 *sub_08002390();

u32 sub_08006C30(u32 a, u32 b, u32 c)
{
    u32 local;
    u8 *p = sub_08002390(b, c, &local);

    if (p == 0 || (u8)(p[4] - 0x2c) > 9)
        return 0;
    return p[4];
}
