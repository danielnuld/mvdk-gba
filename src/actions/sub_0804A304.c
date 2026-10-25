#include "player.h"

struct ActionList {
    u8 pad_00;
    u8 x01;
};

struct Unk03000B90 {
    u8 pad_00[0x20];
    u32 x20;
};

extern struct Player *gUnk_030019AC;
extern struct Unk03000B90 gUnk_03000B90;

u8 sub_0804F038(s32 x, s32 y, s16 w, s16 h);

u8 sub_0804A304(s32 x, s32 y, u16 w, u16 h)
{
    s32 cx = (gUnk_030019AC->x >> 8) + (((struct ActionList *)gUnk_030019AC->x84)->x01 >> 1);
    s32 cy = gUnk_030019AC->y >> 8;
    s32 vx = gUnk_030019AC->x30;

    if (vx < 0)
        vx = -vx;
    if (vx > 0xFF)
        w <<= 1;
    if (cy > y && cy - y < (s16)h && (cx - x >= 0 ? cx - x : x - cx) < (s16)w)
        return 1;
    if (gUnk_03000B90.x20 & 1)
        return sub_0804F038(x, y, w, h);
    return 0;
}
