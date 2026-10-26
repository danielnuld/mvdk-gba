/* NONMATCHING: control flow now follows the ROM (count loop, n != 1 arm first); registers differ: the ROM spills n
 * to sp+0x10 and does not hoist the gUnk_0807820C load or idx + 1 out of the count loop (ours does, rotating the
 * loop entry), so idx lands in sl instead of r7 and the frame is 0x38 instead of 0x3C. */
#include "global.h"

struct Ent { u16 v; s16 pad; s16 x; s16 y; };
struct Hdr { u8 pad[0x18]; u16 n; u16 pad2; u16 off; };
struct Tab { u8 pad[0x108]; struct Hdr *h[1]; };
struct Gfx { u8 pad[0x800C]; u16 map[1]; };
struct EntA { u8 pad[0xC]; u16 idx; u8 f0E : 7; u8 f0E7 : 1; u8 f0F; };
struct Pos { s32 x, y; };
extern u8 gUnk_030008E8;
extern struct Tab *gUnk_08078210;
extern struct Gfx *gUnk_0807820C;

static inline s32 tile(s32 a, s32 b)
{
    return ((((b >> 5) << (gUnk_030008E8 + 5)) + (b & 0x1f)) * 0x20) + ((a >> 5) * 0x400 + (a & 0x1f));
}

static inline void blit(struct Pos *pos, struct Hdr *h, u16 *dst)
{
    struct Ent *e = (struct Ent *)((u8 *)h + (h->off + 0x20));
    struct Ent *end = e + h->n;
    while (e < end) {
        s32 y = e->y + pos->y;
        s32 x = e->x + pos->x;
        dst[tile(x, y)] = e->v;
        e++;
    }
}

void sub_08005C1C(s32 idx, u16 **pp, s32 *px, s32 y)
{
    struct Pos pos;
    s32 n;
    s32 x;
    s32 sx;
    s32 sp0;
    s32 n2;

    x = *px;
    pos.x = x;
    pos.y = y;
    n = 0;
    for (; x < 0x40; x++) {
        u32 v = (*pp)[n];
        struct EntA *e;
        if (v == 0)
            break;
        e = (struct EntA *)((u8 *)gUnk_0807820C + (v - 1) * 4);
        if (e->idx != idx + 1 || e->f0E != x || e->f0F != y)
            break;
        n++;
    }
    if (n != 1) {
        struct Hdr *h = gUnk_08078210->h[idx + 8];
        u16 *dst = gUnk_0807820C->map;
        s32 i;
        sx = *px;
        sp0 = (s32)*pp;
        n2 = n << 1;
        blit(&pos, h, dst);
        pos.x++;
        for (i = 1; i < n - 1; i++) {
            struct Hdr *h2 = gUnk_08078210->h[idx + 4];
            u16 *dst2 = gUnk_0807820C->map;
            blit(&pos, h2, dst2);
            pos.x++;
        }
        h = gUnk_08078210->h[idx + 0xC];
        dst = gUnk_0807820C->map;
        blit(&pos, h, dst);
    } else {
        struct Hdr *h = gUnk_08078210->h[idx];
        u16 *dst = gUnk_0807820C->map;
        sx = *px;
        sp0 = (s32)*pp;
        n2 = 2;
        blit(&pos, h, dst);
    }
    *px = sx - 1 + n;
    *pp = (u16 *)(sp0 + (n2 - 2));
}
