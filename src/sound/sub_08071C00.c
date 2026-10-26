#include "snd.h"

void sub_08071C00(void)
{
    gUnk_03001F10->flags &= 0xFB;
    REG_DMA1CNT = 0xF6600004;
    REG_DMA2CNT = 0xF6600004;
}
