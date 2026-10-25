#include "player.h"

extern u8 gUnk_03000387;
extern u8 gUnk_03001B8C;
extern u8 gUnk_03001B80;

u8 sub_0804F920(u8 v)
{
    if (v) {
        gUnk_03000387 = 1;
        gUnk_03001B8C = 0;
    } else {
        gUnk_03000387 = 2;
        gUnk_03001B80 = v;
    }
}
