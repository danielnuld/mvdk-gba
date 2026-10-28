/* NONMATCHING: registers only (128 diff lines, was 152). Round 10: do { } while (0) around the whole goto-loop body
 * gives the ROM's y copy (adds r5, r3) and loop registers; 2 levels around h = h[idx + 8] lift idx into a low
 * register. Left: ROM idx r7 / y r5 / 0x1f r6 / first dst base sl, ours idx r5 / y r6 / 0x1f r7 / r8, and n << 1 is
 * stored after idx + 0xC (ROM: first). No effect: do-while on h[idx + 0xC], h[idx + 4], h[idx], pos.x/pos.y.
 * Round 11: idx_/y_ parameter copies, do-while(0) on n = 0 and on the final *px/*pp updates: no change (128).
 * Round 12: empty asm("" :: "r"/"+r") on idx, y, x and an address-taken label at every statement of the entry and
 * first loop: all exactly 128 (allocation insensitive to refs there). The ROM hoists *px, *pp, n << 1, pos.x, n - 1
 * and idx + 0xC to stack slots before the first blit, as if the three blits were one loop.
 * Round 13: not worked beyond reading (time box spent on the others). The hoisted stack temps before the first blit (pos.x copy at sp+0x1c, n - 1, idx + 0xC, *px, *pp, n << 1) can only come from loop.c: the first blit is probably inside an outer loop in the original (e.g. one loop over the n pieces choosing h[idx+8]/[idx+4]/[idx+0xC]); worth trying that shape next.
 * Round 14: the hoisted stack temps are loop.c invariants of the blit loops and this draft already has them (same
 * frame, same order but n << 1): the outer-loop idea is moot. The gap is global-alloc order: the ROM allocates the
 * first blit's end pointer (r5, then kicked out to sp+0x34 by reload) and its 0x1f (pseudo 84, prio .179) before idx
 * (r7) and y (r5); here idx (prio .255, refs 9 / live 106) goes first and takes r5. Raising y (do-while(0) or an asm
 * use after pos.y = y) gives y r5 / idx r6 but the spilled slot gets a register (sp 0x38, 246); greedy empty-asm
 * uses of y/idx at every statement: no gain; a mask variable in blit (384); dropping the scan-loop do-while (278) or
 * the 2-level one on h[idx + 8] (150). idx would need refs <= 7 to fall below the 0x1f pseudo.
 * Round 15 (128 -> 78): 46 empty asm("") fillers just before `if (n != 1)` (45 or fewer: no change) stretch idx's
 * live_length so it falls below the first blit's end pointer / 0x1f pseudos: entry and scan-loop registers now match
 * (idx r7, y r5). Left: stack-slot order of the hoisted temps and the h/dst registers of the first blit. The ROM
 * computes n << 1 (PRE insertion for the final *pp += n - 1) right after the *px / *pp loads: its gcse expression
 * index is lower than the first blit's pos.x load (ours: last, index 163), so n << 1 must appear somewhere before the
 * first blit in the original. n as a memory array: same. p[n] instead of p++ in the scan loop: worse (158).
 * Round 16 (78 -> 26, no fillers): the 46 asm("") fillers are gone. gcse's expression hash table has n_insns / 2 | 1
 * buckets; PRE creates the reaching (stack-temp) pseudos in bucket order, and the stack slots follow pseudo numbers.
 * The ROM slot order (pos.x 0x1c, n - 1 0x20, *pp 0x24, *px 0x28, idx + 0xC 0x2c, n << 1 0x30) is exactly what
 * 131 buckets give (n_insns 260-263: at most 3 extra insns allowed); the fillers made it 153. Allocation without
 * fillers: no do-while on h[idx + 8] (idx refs 7, prio .132) and a separate dst3 for the third blit (dst was one
 * pseudo for the first and third blits, refs 6 / prio .150 above idx; split, the first blit's dst falls below):
 * idx r7, dst sl. Left: (1) n << 1 is inserted last of the hoisted temps (gcse expression index 163, ROM: between
 * *pp (1) and pos.x (57), so n << 1 must appear before the first blit in the original; p[n], p = p0 + n, *pp + n
 * forms of the scan loop: worse, no giv since n is in memory). Third blit: `q = &pos` assigned between h and dst3
 * fixes its registers (78 -> 26); left there: ROM has `mov sb, sp` between the h address and its load (a block
 * temp for the address or a statement expression: the (idx + 0xC) * 4 gets hoisted, 90).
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

void sub_08005C1C(s32 idx, u16 **pp, s32 *px, s32 y)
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
    loop:
        do { if (*p != 0) {
            struct Gfx *g = gUnk_0807820C;
            struct EntA *e = (struct EntA *)((u8 *)g + (*p - 1) * 4);
            if (e->idx == idx + 1 && e->f0E == x && e->f0F == y) {
                p++;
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
        h = gUnk_08078210->h[idx + 8];
        dst = gUnk_0807820C->map;
        blit(&pos, h, dst);
        pos.x++;
        for (i = 1; i < n - 1; i++) {
            struct Hdr *h2;
            u16 *dst2;
            h2 = gUnk_08078210->h[idx + 4];
            dst2 = gUnk_0807820C->map;
            blit(&pos, h2, dst2);
            pos.x++;
        }
        {
        u16 *dst3;
        struct Pos *q;
        h = gUnk_08078210->h[idx + 0xC];
        q = &pos;
        dst3 = gUnk_0807820C->map;
        blit(q, h, dst3);
        }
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
