/* NONMATCHING: structure follows the ROM (un-hoisted first loop, n!=1 arm first, x = *px loaded straight into x, the 0807820C base added before the index, pos.x saved before each blit and pos.x = saved + 1 after). Round 10 (210 -> 194): 4 nested do { } while (0) around the idx test put idx in a low register (r5; ROM r7, ours was sb). Left: y keeps its r3 preference (ROM copies y to r5 and loads x into r3; ours x in r4), so the blit loops rotate registers; PRE temp stack slots in another order. Tried: wrapping the x/y tests, x++, pos stores, blit calls (1-16 levels), pos.y in the compare, a y_ parameter copy, the matched sibling sub_08003EBC's put()/XY/u8* forms (268): worse or no change.
 * Round 12: greedy empty asm r(x/y/idx/n) in the first loop: 194 -> 192 only (not kept); address-taken label at entry statements: worse (214-224).
 * Round 13 (194 -> 182): x avoided r3 because y's pseudo prefers r3 (its entry copy) and global alloc's first pass skips
 * registers another conflicting pseudo prefers; `y = y_; asm("" : "+r"(y));` (y_ the parameter) drops that
 * preference: x now r3 and y copied out of r3 as in the ROM. Left: idx r5 / y r6 (ROM idx r7 / y r5); grid of
 * do-while levels on the idx test (0-6), the y test (0-4) and q++ (0-3): no better.
 * Round 14: not retried (normalised diff 32; time spent on sub_0800ED18 / sub_0803095C).
 * Round 15: not worked (time).
 * Round 16: not worked (time spent on sub_08038DF4 / sub_08028E44 / sub_0804138C).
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

void sub_08005958(s32 idx, u16 **pp, s32 *px, s32 y_)
{
    s32 y;
    struct Pos pos;
    s32 n;
    s32 sx;
    s32 sp0;
    s32 n2;
    s32 x;

    y = y_; asm("" : "+r"(y));
    x = *px;
    pos.x = x;
    pos.y = y;
    n = 0;
    if (x < 0x40) {
        u16 *q = *pp;
        u32 v;
        struct EntA *e;

    loop:
        v = *q;
        if (v == 0) goto done;
        { u32 b = (u32)gUnk_0807820C; e = (struct EntA *)(b + (v - 1) * 4); }
        do { do { do { do { if (e->idx != idx + 1) goto done; } while (0); } while (0); } while (0); } while (0);
        if (e->f0E != x) goto done;
        if (e->f0F != y) goto done;
        q++;
        n++;
        x++;
        if (x < 0x40) goto loop;
    }
done:
    if (n != 1) {
        struct Hdr *h = gUnk_08078210->h[idx + 2];
        u16 *dst = gUnk_0807820C->map;
        s32 i;
        {
            s32 ox = pos.x;
            blit(&pos, h, dst);
            pos.x = ox + 1;
        }
        for (i = 1; i < n - 1; i++) {
            struct Hdr *h2 = gUnk_08078210->h[idx + 1];
            u16 *dst2 = gUnk_0807820C->map;
            s32 ox = pos.x;
            blit(&pos, h2, dst2);
            pos.x = ox + 1;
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
