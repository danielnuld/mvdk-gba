/* NONMATCHING: registers only (out/index params get r4/r3 instead of r3/r4; t not reusing r1) */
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
    x += y * 64;
    t = gUnk_0807820C->tiles[x];
    if (t == 0)
        return 0;
    t--;
    rec = (struct Rec *)((u8 *)gUnk_0807820C + (u16)t * 4);
    w = rec->w;
    out[0] = w;
    h = rec->h;
    out[0] = w << 11;
    out[1] = h << 11;
    v = rec->flags;
    if (v & 0x8000)
        return 0;
    v--;
    if (index != NULL)
        *index = v;
    return *(u32 *)(gUnk_08078210 + 0x108 + v * 4);
}
