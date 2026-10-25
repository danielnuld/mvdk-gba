#include "player.h"

extern s32 gUnk_030019D0[2];

void sub_08034238(void);
void sub_08033588(s32 x, s32 y, s32 n);
void sub_0800EEC0(void);

void sub_08040F9C(void)
{
    sub_08034238();
    sub_08033588(gUnk_030019D0[0] << 7, gUnk_030019D0[1] << 7, 0x300);
    sub_0800EEC0();
}
