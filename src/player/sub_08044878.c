#include "player.h"

extern u8 gUnk_03001B74;
extern u8 gUnk_03001B64;
extern u8 gUnk_03001B68;
extern u8 gUnk_03001B50;
extern u8 gUnk_03001B5C;

void sub_0803E128(s16 index, u16 frameNum);

u8 sub_08044878(struct Player *p)
{
    struct Player *o;

    if (gUnk_03001B74 != 0 && p->boxBottom > gPlayer[gUnk_03001B74].boxBottom + 0x1800) {
        o = &gPlayer[gPlayer[gUnk_03001B74].x48];
        if (o->x04 == 0xD)
            sub_0803E128(o->x3D, 0xC);
        else
            sub_0803E128(o->x3D, 0x10);

        if (gUnk_03001B64 == gUnk_03001B74) {
            if (gUnk_03001B50 != 0) {
                o = &gPlayer[gPlayer[gUnk_03001B50].x48];
                if (o->x04 == 0xD)
                    sub_0803E128(o->x3D, 0xC);
                else
                    sub_0803E128(o->x3D, 0x10);
                gUnk_03001B64 = gUnk_03001B50;
                gUnk_03001B50 = 0;
            } else {
                gUnk_03001B64 = 0;
                gUnk_03001B68 = 0;
            }
            gUnk_03001B74 = 0;
            gUnk_03001B5C = 0;
            return 1;
        } else {
            o = &gPlayer[gPlayer[gUnk_03001B64].x48];
            if (o->x04 == 0xD)
                sub_0803E128(o->x3D, 0xC);
            else
                sub_0803E128(o->x3D, 0x10);
            gUnk_03001B50 = 0;
            gUnk_03001B74 = 0;
            gUnk_03001B5C = 0;
            return 1;
        }
    }
    return 0;
}
