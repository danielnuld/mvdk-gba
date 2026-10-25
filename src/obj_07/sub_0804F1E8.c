#include "player.h"

extern u8 gUnk_03001B84;
extern u8 gUnk_03001B8C;
extern u8 gUnk_0300038B;

void sub_0804F1E8(u8 v)
{
    if (v == 0)
        gUnk_03001B84 = 1;
    gUnk_03001B8C = gUnk_0300038B = v;
}
