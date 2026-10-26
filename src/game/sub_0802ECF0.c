#include "global.h"

struct Sd {
    u8 pad[0xCC];
    u32 xCC;
    u32 xD0;
};

extern struct Sd *gUnk_030001C4;
void sub_08034898(u32 a);

void sub_0802ECF0(void)
{
    if (gUnk_030001C4->xCC != 0) sub_08034898(0);
    *(volatile u16 *)0x04000000 &= 0xFEFF;
    gUnk_030001C4->xD0 = 0;
}
