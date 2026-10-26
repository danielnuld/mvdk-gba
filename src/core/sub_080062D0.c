#include "global.h"

struct Ent { u16 v; s16 pad; s16 x; s16 y; };
extern struct Ent *gUnk_030008DC;
extern u32 gUnk_030008EC;
extern u8 gUnk_030008E8;
struct Gfx { u8 pad[0x800C]; u16 map[1]; };
extern struct Gfx *gUnk_0807820C;
extern volatile s32 gUnk_08078234[];
void sub_08039B64();

static inline s32 tile(s32 a, s32 b)
{
    return ((((b >> 5) << (gUnk_030008E8 + 5)) + (b & 0x1f)) * 0x20) + ((a >> 5) * 0x400 + (a & 0x1f));
}

void sub_080062D0(void)
{
    struct Ent *e = gUnk_030008DC;
    struct Ent *end = e + *(u32 *)((u8 *)e + 0xF0);
    while (e < end) {
        s32 y = e->y + gUnk_08078234[1];
        s32 x = e->x + gUnk_08078234[0];
        gUnk_0807820C->map[tile(x, y)] = e->v;
        e++;
    }
    *(u32 *)((u8 *)gUnk_030008DC + 0xF0) = 0;
    if (gUnk_030008EC != 0xFFFFFFFF) {
        sub_08039B64((u8)gUnk_030008EC);
        gUnk_030008EC = 0xFFFFFFFF;
    }
}
