#include "global.h"

struct Cam {
    s32 x;
    s32 y;
    u8 x08;
    u8 pad;
    s16 x0A;
    s16 x0C;
};

extern struct Cam gUnk_030009B0;
extern u16 gKeysHeld;

s32 sub_080066FC();

void sub_08006E28(void)
{
    s32 box[4];

    if ((gKeysHeld & 1) != 0 && gUnk_030009B0.x08 != 0)
        gUnk_030009B0.x0A = 0xFD80;
    gUnk_030009B0.x0A = 0;
    gUnk_030009B0.x0C = 0;
    if ((gKeysHeld & 0x10) != 0)
        gUnk_030009B0.x0C = 0x100;
    else if ((gKeysHeld & 0x20) != 0)
        gUnk_030009B0.x0C = 0xFF00;
    if ((gKeysHeld & 0x40) != 0)
        gUnk_030009B0.x0A = 0xFF00;
    else if ((gKeysHeld & 0x80) != 0)
        gUnk_030009B0.x0A = 0x100;
    if ((gKeysHeld & 0x200) != 0) {
        gUnk_030009B0.x0C = 0xFF00;
        gUnk_030009B0.x0A = 0xFF00;
    } else if ((gKeysHeld & 0x100) != 0) {
        gUnk_030009B0.x0C = 0x100;
        gUnk_030009B0.x0A = 0x100;
    }
    box[0] = gUnk_030009B0.x;
    box[1] = gUnk_030009B0.y;
    box[2] = box[0] + 0x800;
    box[3] = box[1] + 0x1000;
    if (gUnk_030009B0.x0C != 0 && sub_080066FC(box, gUnk_030009B0.x0C, 0, 0) != 0)
        gUnk_030009B0.x0C = 0;
    gUnk_030009B0.x += gUnk_030009B0.x0C;
    box[0] += gUnk_030009B0.x0C;
    box[2] += gUnk_030009B0.x0C;
    gUnk_030009B0.x08 = 0;
    if (gUnk_030009B0.x0A != 0 && sub_080066FC(box, 0, gUnk_030009B0.x0A, 0) != 0)
        gUnk_030009B0.x0A = 0;
    gUnk_030009B0.y += gUnk_030009B0.x0A;
    if (gUnk_030009B0.x0A > 0x200)
        gUnk_030009B0.x0A = 0x200;
    if ((gUnk_030009B0.y >> 8) > 0x9f) {
        gUnk_030009B0.y = 0;
        gUnk_030009B0.x0A = 0;
    }
}
