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

u32 sub_0800241C(s32 *point, s32 *out, s32 *index)
{
    s32 x, y;
    u32 i;
    struct Rec *rec;
    u32 w, h;

    x = point[0] >> 11;
    y = point[1] >> 11;
    if (index != NULL)
        *index = 0;
    {
    s32 k = y * 64 + x;
    i = gUnk_0807820C->tiles[k];
    }
    if (i == 0)
        return 0;
    rec = (struct Rec *)((u8 *)gUnk_0807820C + (u16)(i - 1) * 4);
    w = rec->w;
    out[0] = w;
    h = rec->h;
    out[0] = w << 11;
    out[1] = h << 11;
    i = rec->flags;
    if ((u16)i-- & 0x8000)
        return 0;
    if (index != NULL)
        *index = i;
    return gUnk_08078210->x108[i];
}
