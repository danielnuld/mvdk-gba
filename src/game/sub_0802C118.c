#include "global.h"

u32 sub_0802C118(u32 *p)
{
    if (p == 0 || (s32)p[0] >= 0 || (p[0] & 0x7FFFFFFF) <= 0x6C || p[0x6C / 4] == 0)
        return 0;
    return 1;
}
