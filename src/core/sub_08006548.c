#include "global.h"

struct Ent { u16 v; s16 pad; s16 x; s16 y; };
struct Hdr { u8 pad[0x18]; u16 n; u16 pad2; u16 off; };
extern u8 gUnk_030008E8;

static inline s32 tile(s32 a, s32 b)
{
    return ((((b >> 5) << (gUnk_030008E8 + 5)) + (b & 0x1f)) * 0x20) + ((a >> 5) * 0x400 + (a & 0x1f));
}

void sub_08006548(s32 px, s32 py, struct Hdr *h, u16 *dst)
{
    struct Ent *e = (struct Ent *)((u8 *)h + (h->off + 0x20));
    struct Ent *end = e + h->n;
    while (e < end) {
        s32 y = e->y + py;
        s32 x = e->x + px;
        dst[tile(x, y)] = e->v;
        e++;
    }
}
