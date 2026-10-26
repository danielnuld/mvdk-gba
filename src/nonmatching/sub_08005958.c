/* NONMATCHING: structure now follows the ROM (un-hoisted first loop, n!=1 arm first, *px/*pp updates hoisted by gcc); left: idx in sb (ROM r7) and loop regs rotated, and the ROM saves pos.x before each blit loop guard (gcse PRE) for the pos.x++ */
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

void sub_08005958(s32 idx, u16 **pp, s32 *px, s32 y)
{
    struct Pos pos;
    s32 n;
    s32 sx;
    s32 sp0;
    s32 n2;
    s32 x;

    pos.x = *px;
    pos.y = y;
    n = 0;
    x = pos.x;
    if (x < 0x40) {
        u16 *q = *pp;
        u32 v;
        struct EntA *e;

    loop:
        v = *q;
        if (v == 0)
            goto done;
        e = (struct EntA *)((u8 *)gUnk_0807820C + (v - 1) * 4);
        if (e->idx != idx + 1)
            goto done;
        if (e->f0E != x)
            goto done;
        if (e->f0F != y)
            goto done;
        q++;
        n++;
        x++;
        if (x < 0x40)
            goto loop;
    }
done:
    if (n != 1) {
        struct Hdr *h = gUnk_08078210->h[idx + 2];
        u16 *dst = gUnk_0807820C->map;
        s32 i;
        blit(&pos, h, dst);
        pos.x++;
        for (i = 1; i < n - 1; i++) {
            struct Hdr *h2 = gUnk_08078210->h[idx + 1];
            u16 *dst2 = gUnk_0807820C->map;
            blit(&pos, h2, dst2);
            pos.x++;
        }
        h = gUnk_08078210->h[idx + 3];
        dst = gUnk_0807820C->map;
        blit(&pos, h, dst);
    } else {
        struct Hdr *h = gUnk_08078210->h[idx];
        u16 *dst = gUnk_0807820C->map;
        blit(&pos, h, dst);
    }
    *px += n - 1;
    *pp += n - 1;
}
