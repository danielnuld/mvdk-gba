#include "player.h"

extern struct Player *gUnk_030019AC;
extern u8 gUnk_03001D00;
extern u8 gUnk_03001D54;
extern u32 gUnk_03001D50;
extern u8 gUnk_03001980;

void sub_08039B64(u8 i)
{
    if (i < 20) {
        if (i == gUnk_030019AC->x4C)
            gUnk_030019AC->x4C = -1;
        if (i == (s8)gUnk_030019AC->x0B)
            gUnk_030019AC->x0B = 0xFF;
        if (i == (s8)gUnk_030019AC->x43)
            gUnk_030019AC->x43 = 0xFF;

        if (gPlayer[i].x00 == 0xB0)
            gUnk_03001D00 &= 0xFD;
        else if (gPlayer[i].x00 == 0xAE)
            gUnk_03001D00 &= 0xFE;
        else if (gPlayer[i].x00 == 0xCA)
            gUnk_03001D00 &= 0xFB;
        else if (gPlayer[i].x00 == 0xC8) {
            gUnk_03001D54 = 0;
            gUnk_03001D50 = 0;
        }

        if (gPlayer[i].x98 == 1) {
            if (gPlayer[i].xA0 != 0)
                gPlayer[i].xA0 = 0;
            gPlayer[i].x98 = 0;
            gPlayer[i].x99 = 0;
            gUnk_03001980--;
        }
    }
}
