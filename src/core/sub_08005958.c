/* Same shape as sub_08005C1C (h[idx + 2] / [idx + 1] / [idx + 3]). Dead cycle u = t + n / t = u + (n << 1) in the scan loop (t, u never initialised, never used otherwise): it
 * survives cse's delete_trivially_dead_insns (each feeds the other) so gcse's expression table sees n << 1 before
 * the first blit, which puts the PRE copy of n << 1 third among the hoisted stack temps as in the ROM; flow then
 * deletes both insns (no code). See tools/agents/tricks.txt.
 */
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
    s32 x;

    x = *px;
    pos.x = x;
    pos.y = y;
    n = 0;
    if (x < 0x40) {
        u16 *p = *pp;
        s32 t, u;
    loop:
        u = t + n;
        do { if (*p != 0) {
            struct Gfx *g = gUnk_0807820C;
            struct EntA *e = (struct EntA *)((u8 *)g + (*p - 1) * 4);
            if (e->idx == idx + 1 && e->f0E == x && e->f0F == y) {
                p++;
                t = u + (n << 1);
                n++;
                x++;
                if (x < 0x40)
                    goto loop;
            }
        } } while (0);
    }
    if (n != 1) {
        struct Hdr *h;
        u16 *dst;
        s32 i;
        h = gUnk_08078210->h[idx + 2];
        dst = gUnk_0807820C->map;
        blit(&pos, h, dst);
        pos.x++;
        for (i = 1; i < n - 1; i++) {
            struct Hdr *h2;
            u16 *dst2;
            h2 = gUnk_08078210->h[idx + 1];
            dst2 = gUnk_0807820C->map;
            blit(&pos, h2, dst2);
            pos.x++;
        }
        blit(&pos, gUnk_08078210->h[idx + 3], gUnk_0807820C->map);
    } else {
        struct Hdr *h;
        u16 *dst;
        h = gUnk_08078210->h[idx];
        dst = gUnk_0807820C->map;
        blit(&pos, h, dst);
    }
    *px += n - 1;
    *pp += n - 1;
}
