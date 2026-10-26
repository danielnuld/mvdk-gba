#include "global.h"

extern u16 gUnk_03001730[];
extern s32 gUnk_03001C04;
extern s32 gUnk_03001BE4;
extern s32 gUnk_03001BEC;
extern s32 gUnk_03001C0C;
extern s32 gUnk_03001C08;
extern s32 gUnk_03001C1C;
extern s32 gUnk_03001C20;
extern s32 gUnk_03001BF4;

void sub_080082C8(void)
{
    gUnk_03001730[0] = gUnk_03001C04 >> 8;
    gUnk_03001730[2] = gUnk_03001BE4 >> 8;
    gUnk_03001730[4] = gUnk_03001BEC >> 8;
    gUnk_03001730[6] = gUnk_03001C0C >> 8;
    gUnk_03001730[1] = gUnk_03001C08 >> 8;
    gUnk_03001730[3] = gUnk_03001C1C >> 8;
    gUnk_03001730[5] = gUnk_03001C20 >> 8;
    gUnk_03001730[7] = gUnk_03001BF4 >> 8;
}
