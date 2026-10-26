#include "snd.h"

void sub_080720E4(void)
{
    s16 *p = (s16 *)((u8 *)gUnk_03001F10 + 0x14BA);

    if (*p >= 0) {
        *(s16 *)((u8 *)gUnk_03001F10 + 0x14C0) = *p;
        {
            u32 v = 0xFFFF;
            *p = v;
        }
    }
}
