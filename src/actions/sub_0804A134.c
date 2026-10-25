#include "player.h"

extern struct { u8 pad[0x12]; s16 x12; } gUnk_03000B90;

u8 sub_0802CF20(struct Player *p);

u8 sub_0804A134(struct Player *p)
{
    if (gUnk_03000B90.x12 != 2 || sub_0802CF20(p) == 0)
        return 0;
    return 1;
}
