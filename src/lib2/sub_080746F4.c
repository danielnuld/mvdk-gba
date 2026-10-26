#include "global.h"

u32 sub_080746F4(void *a, u32 (*fn)(void *))
{
    if (fn(a) != 0)
        return 0x8004;
    return 0;
}
