#include "global.h"

extern u8 gUnk_03000A10[];

void sub_0806E594(u16 *, u16 *, u16 *);

void sub_0800F0A8(u16 *a, u16 *b, u16 *c)
{
    if (gUnk_03000A10[0x30] == 1)
        sub_0806E594(a, b, c);
}
