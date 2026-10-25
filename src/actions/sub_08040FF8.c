#include "player.h"

extern u8 gUnk_030019C0[];
extern u8 gUnk_03001A10[];
extern u8 gUnk_030019F4;
extern u8 gUnk_03001990;
extern u8 gUnk_03001944;

void sub_08040FF8(void)
{
    s16 i;

    for (i = 0; i < 10; i++)
        gUnk_03001A10[i] = gUnk_030019C0[i] = 0;
    gKeysPressed = gKeysHeld = gUnk_03001944 = gUnk_03001990 = gUnk_030019F4 = 0;
}
