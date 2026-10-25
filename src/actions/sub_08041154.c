#include "player.h"

extern struct OamData gUnk_03000EA0[];

/* makes shadow OAM entry i semi-transparent */
void sub_08041154(u16 i)
{
    gUnk_03000EA0[i].objMode = 1;
}
