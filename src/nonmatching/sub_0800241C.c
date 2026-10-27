/* NONMATCHING: 6 diff lines, registers only: the tile value t gets r0 (ROM r1, so ldrh r1/cmp r1/subs r1 in place). Fixed so far: (u16)v-- test swaps out/index priority, a block-scoped i = y*64+x, a struct with a[] at 0x108 for the return, t = (u16)(t - 1). Tried: t as the address var, u16/s32 t, reload of tiles[i], goto/nested returns */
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
extern u8 *gUnk_08078210;

u32 sub_0800241C(s32 *point, s32 *out, s32 *index)
{
    s32 x, y;
    u32 t;
    struct Rec *rec;
    s32 v;
    u32 w, h;

    x = point[0] >> 11;
    y = point[1] >> 11;
    if (index != NULL)
        *index = 0;
    {
    s32 i = y * 64 + x;
    t = gUnk_0807820C->tiles[i];
    }
    if (t == 0)
        return 0;
    t = (u16)(t - 1);
    rec = (struct Rec *)((u8 *)gUnk_0807820C + t * 4);
    w = rec->w;
    out[0] = w;
    h = rec->h;
    out[0] = w << 11;
    out[1] = h << 11;
    v = rec->flags;
    if ((u16)v-- & 0x8000)
        return 0;
    if (index != NULL)
        *index = v;
    return ((struct { u8 pad[0x108]; u32 a[1]; } *)gUnk_08078210)->a[v];
}
