#include "player.h"

u8 sub_080044CC(void);

u8 sub_08049BAC(void)
{
    if (!sub_080044CC())
        return 1;
    return 0;
}
