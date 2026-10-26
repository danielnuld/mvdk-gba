#include "global.h"

struct Rec {
    u8 pad[0xC];
    u16 flags;
    u8 w : 7;
    u8 pad2 : 1;
    u8 h;
};

struct Map {
    s32 head;
    u8 pad[0x6008];
    u16 tiles[1];
};

extern struct Map *gUnk_0807820C;
struct U { u8 pad[0x108]; u32 x108[1]; };
extern struct U *gUnk_08078210;

u32 sub_08002390(s32 *point, s32 *out, s32 *index)
{
    s32 x, y;
    u32 i;
    struct Rec *rec;
    s32 v;
    u32 w, h;

    x = point[0] >> 3;
    y = point[1] >> 3;
    if (index != NULL)
        *index = 0;
    i = y * 64 + x;
    if (i > 0xFFF)
        return 0;
    i = gUnk_0807820C->tiles[i];
    if (i == 0)
        return 0;
    rec = (struct Rec *)((u8 *)gUnk_0807820C + (u16)(i - 1) * 4);
    w = rec->w;
    out[0] = w;
    h = rec->h;
    out[0] = w << 3;
    out[1] = h << 3;
    v = rec->flags;
    if ((u16)v-- & 0x8000)
        return 0;
    if (index != NULL)
        *index = v;
    return gUnk_08078210->x108[v];
}
