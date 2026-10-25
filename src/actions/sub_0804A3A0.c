#include "player.h"

struct ActionList {
    u8 pad_00;
    u8 x01;
};

extern struct Player *gUnk_030019AC;
extern struct { u8 pad[0x20]; u32 x20; } gUnk_03000B90;

u8 sub_0804F0C4(s32 x, s32 y, s16 w, s16 h);

u8 sub_0804A3A0(s32 x, s32 y, s16 w, s16 h)
{
    s32 px = (gUnk_030019AC->x >> 8) + (((struct ActionList *)gUnk_030019AC->x84)->x01 >> 1);
    s32 py = gUnk_030019AC->y >> 8;

    if (py <= y)
        return 0;
    if (py - y < h && (px - x >= 0 ? px - x : x - px) < w)
        return 0;
    if (gUnk_03000B90.x20 & 1)
        return sub_0804F0C4(x, y, w, h);
    return 1;
}
