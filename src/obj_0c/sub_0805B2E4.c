#include "player.h"

extern u32 gUnk_03001CB0[];
extern u16 gUnk_03000452;

void sub_0805B2E4(u32 v)
{
    gUnk_03001CB0[gUnk_03000452] = v;
    gUnk_03000452++;
}
