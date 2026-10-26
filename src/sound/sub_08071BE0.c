#include "snd.h"

void sub_08071BE0(void)
{
    REG_DMA1CNT = 0;
    REG_DMA2CNT = 0;
    gUnk_03001F10->flags |= 4;
}
