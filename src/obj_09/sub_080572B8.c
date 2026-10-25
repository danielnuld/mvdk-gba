#include "player.h"

extern u32 gUnk_03001BE8;
extern void (*gUnk_03000A00)(void);

void sub_080572B8(u32 *o)
{
    if (gUnk_03001BE8 == *o)
        gUnk_03000A00();
    gUnk_03001BE8++;
}
