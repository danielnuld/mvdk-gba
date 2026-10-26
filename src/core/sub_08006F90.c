#include "player.h"

extern struct OamData gUnk_03000EA0;
extern s32 gUnk_030009B0[];
extern s16 gUnk_03001724;
extern u8 gUnk_030012F4;

void sub_08006F90(void)
{
    gUnk_03000EA0.x = ((gUnk_030009B0[0] >> 8) - gUnk_03001724 - 4) & 0xFF;
    gUnk_03000EA0.y = (gUnk_030009B0[1] >> 8) - gUnk_030012F4;
    gUnk_03000EA0.affineMode = 0;
    gUnk_03000EA0.tileNum = 0;
}
