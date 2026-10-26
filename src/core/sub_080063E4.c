#include "global.h"

struct Ent { u16 v; s16 pad; s16 x; s16 y; };
struct Hdr { u8 pad[0x18]; u16 n; u16 pad2; u16 off; };
struct Tab { u8 pad[0x108]; struct Hdr *h[1]; };
extern u8 gUnk_030008E8;
extern struct Tab *gUnk_08078210;
struct Gfx { u8 pad[0x600C]; u16 map[1]; };
extern struct Gfx *gUnk_0807820C;
s32 sub_08001CE0();

static inline s32 tile(s32 a, s32 b)
{
    return ((((b >> 5) << (gUnk_030008E8 + 5)) + (b & 0x1f)) * 0x20) + ((a >> 5) * 0x400 + (a & 0x1f));
}

void sub_080063E4(volatile s32 *pos, s32 idx, u16 *dst)
{
    struct Hdr *h = gUnk_08078210->h[idx];
    struct Ent *e = (struct Ent *)((u8 *)h + (h->off + 0x20));
    struct Ent *end = e + h->n;
    s32 v = sub_08001CE0(pos, idx, 0);
    if (v >= 0) {
        while (e < end) {
            s32 y = e->y + pos[1];
            s32 x = e->x + pos[0];
            s32 k = y * 0x40 + x;
            dst[tile(x, y)] = e->v;
            gUnk_0807820C->map[k] = v;
            e++;
        }
    }
}
