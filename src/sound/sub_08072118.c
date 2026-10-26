#include "snd.h"

void sub_08072118(void)
{
    u8 *m = (u8 *)gUnk_03001F10;
    s16 *p = (s16 *)(m + 0x14BA);

    if (*p == -1)
        *p = *(s16 *)(m + 0x14C0);
}
