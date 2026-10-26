#include "global.h"

extern u8 gUnk_03001740;
extern u16 gKeysPressed;

u32 sub_08034004(void)
{
    if (gUnk_03001740 != 0 && (gKeysPressed & 9) != 0)
        return 1;
    return 0;
}
