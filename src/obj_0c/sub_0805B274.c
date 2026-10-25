#include "player.h"

extern u16 gUnk_0300043A;
extern u16 gUnk_03000452;
extern s8 gUnk_03000B80;
extern u8 gUnk_03000455;
extern u8 gUnk_03000454;
extern u8 gUnk_03000438;
extern u8 gUnk_03001B6C;
extern u16 gUnk_03000428;
extern u8 gUnk_0300042A;

void sub_0805B274(void)
{
    gUnk_0300043A = 0;
    gUnk_03000452 = 0;
    if (gUnk_03000B80 == 1)
        gUnk_03000455 = 4;
    else
        gUnk_03000455 = 5;
    gUnk_03000454 = 0;
    gUnk_03000438 = 0;
    gUnk_03001B6C = 0;
    gUnk_03000428 = 600;
    gUnk_0300042A = 0;
}
