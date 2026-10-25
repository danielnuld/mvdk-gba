#include "player.h"

extern void *gUnk_03001C18;
void *sub_08034854(u32 size);

void sub_0805727C(void)
{
    void **dst = &gUnk_03001C18;
    *dst = sub_08034854(0x280);
}
