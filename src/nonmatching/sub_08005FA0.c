/* NONMATCHING (diff 114 lines, was 224): first loop matches (static inline put() taking a Pos pointer); the final store is
 * gUnk_030008DC->n = h->n (no local). Round 10: sub_08040E04 returns u32 (no zero-extension; its result goes to
 * sub_08038BA4 as is); `if (res >= 0) { rect } else { err; goto end; }` then the i loop gives the ROM layout; a
 * `struct Pos *pp = &gUnk_030008C8` local (x0/y read in a do-while) puts the pointer in r6; `u32 *pi = &gUnk_0300092C`
 * gives the ROM's address-then-deref order; the second h[idx] read through ((struct Tab volatile *)tab)->h[idx].
 * Left: CSE keeps the h[idx] address (ROM recomputes tab + 0x108 + idx*4 with 0x108 kept in r5); place-loop registers
 * (ROM hoists &gUnk_030008C8 into sb after h->off/h->n); rect loop: ROM y in sl, x0 r7, xend r4, k r3 (ours y r3).
 * Tried: natural `for (y = y0; y < y0 + hg; y++) for (x ...) map[y * 0x40 + x]` (worse), do-while on k / the store.
 * Round 11: do-while hill-climb (levels 1-3) over the body: 132 -> 130 only (not kept).
 * Round 12: second h[idx] read after an empty `asm("" : "+r"(tab))` (or a t2 copy) instead of the volatile cast: the
 * address is recomputed but 0x108 is rematerialised instead of CSE'd in r5 (154); explicit `off = 0x108` with
 * `*(struct Hdr **)((u8 *)tab + off + idx * 4)` reads (168). Same r5 0x108 shape as sub_080041B8.
 * Round 13: the sub_08006968 lever (h2 = tab hidden by `asm("" : "+r"(h2))`, read through h2) at 3 placements, and
 * a hidden idx copy for the second read: 164-200. Unchanged.
 * Round 14: the 0x108 shape itself is solved: `u32 q = idx * 4; u32 k = 0x108; asm("" : "+r"(k));` read through
 * `*(struct Hdr **)((u8 *)tab + k + q)`, and the second read after `asm("" : "+r"(tab))` gives the ROM insns (k shared,
 * address recomputed) but regs tab r1 / idx r2 / k r2 (ROM r2/r1/r5): -dg shows tab and q/k prefer r1, so idx avoids
 * it (156 raw). do-while on idx (allocated first) does not help: the r1 preference wins. Not kept.
 * Round 15: sub_080041B8 matched with a function-wide `off = 0x108` kept unallocated by `asm("" :: "g"(off))` at the
 * end (REG_EQUIV constant reloaded at each use). Here cse folds off into `(plus tab 264)` so the pseudo is only used by
 * the asm; with the second read after `asm("" : "+r"(tab))` the 264 reload goes to r7 (ROM r5), tab r1 / idx r2: 168
 * (greedy asm("" :: "r"(tab)) after pe: 150). Not kept.
 * Round 16 (132 -> 114; 82 with pool/branch offsets normalised): 0x108 read solved: the k=0x108 (asm +r) variable
 * is reused as the second h[idx] result o (one pseudo live across the call: r5 as in the ROM), idx *= 4 in place,
 * `do { idx = *pi; } while (0)` (tab r2 / idx r1). place(): off, n, `List **pl`, a local `qq = &gUnk_030008C8`, p,
 * s = (*pl)->e, pe, and `m = map; m += t` give the ROM insns (left: reload regs in the loop, r7 vs r5 for the sb
 * load, an extra `mov r7, r8`). sub_08038DF4 arg via `({ u32 *pj = &gUnk_0300092C; *pj - ...; })` matches.
 * Rect loop left: ROM keeps y in r1 and y1 = y + 1 in sl (x0 r7, w r4, k r3, hoisted 0x600C r5 / map ptr r6); ours
 * merges y1 into y (r3, highest priority after the count). Tried: asm("+r"(y1)) (separate pseudo, still r3 by
 * preference), fillers after the inner loop / after y = y1, do-while levels on k/x/y1 (they also raise y), asm(k)
 * uses after the inner loop, natural map[(y << 6) + x] inner loop (128): none better.
 * Round 17 (114 -> 106): the rect fill is a static inline rect(pp, w, hg, res) called as rect(pp, sub_08040D94(id),
 * sub_08040DCC(id), res): inlined bodies get constants folded into the insn (integrate.c subst_constants), so
 * 0x600C is a literal in `g + 0x600C` and reload materialises it inside the inner loop (`ldr r5, [pc]`) as the ROM,
 * while the symbol load is hoisted only to the inner preheader (r6); the non-inline form always makes a const pseudo
 * that loop.c hoists (threshold 26 > loop size). Left: registers only (ROM k r3, w r4, x0 r7, y r1, y1 sl; ours y r3
 * first by priority, k r4, x0 r5, w sl; y/y1 always merged). Tried: y = y1 form, asm("+r"(y1)) (134), asm use of id
 * after the loop (160), natural map[(y << 6) + x] (giv, 144), row() inline, param order: all 106 or worse.
 * Round 18 (106 -> 104): `idx *= 4` before `k = 0x108; asm +r(k)` (ROM lsls before the 0x108 movs/lsls).
 * Analysis of the rest: the place-loop reload registers (ROM r5 for the sb load / #0x1f in r7 / ip load r0 ...)
 * and the rect inner loop's 0x600C reload (ROM r5, ours r7) have one cause: r5 is not in our reload spill set
 * because x0 takes r5 (ROM r7); the rotation then differs everywhere after. In the ROM x0 avoids r5 and r6
 * (r6 = pp, r5 = ?: id is dead after the DCC call, nothing visible lives in r5) and y takes r1 while ours gets
 * r3 through a hard_reg_preferences bit for r3 shared by y and y1 (origin not found: no copy with a local r3
 * pseudo; -dg prints `260 preferences: 3`), and y1 then reuses y's register (ROM sl). Tried: y1 explicit
 * (`for (; y < hg; ) { ... y = y1; }`, while loop, asm "r"/"+r"(y) at the body end: 104-154), the x0/y loads
 * without / with a single do-while (x0 6 refs: still r5).
 */
#include "global.h"

struct Ent { u16 v; s16 pad; s16 x; s16 y; };
struct Hdr { u8 pad[0x18]; u16 n; u16 pad2; u16 off; };
struct Tab { u32 pad0; u32 count; u8 pad[0x100]; struct Hdr *h[1]; };
struct Gfx { u8 pad[0x600C]; u16 map[1]; };
struct Gfx2 { u8 pad[0x800C]; u16 map[1]; };
struct Pos { s32 x, y; };
struct List { struct Ent e[30]; u32 n; };

extern u8 gUnk_030008E8;
extern struct List *gUnk_030008DC;
extern struct Pos gUnk_0807822C;
extern struct Gfx2 *gUnk_0807820C;
extern u8 gUnk_03000934;
extern s32 gUnk_03000928;
extern u32 gUnk_0300092C;
extern s32 gUnk_030008D0;
extern struct Tab *gUnk_08078210;
extern struct Pos gUnk_030008C8;
extern s32 gUnk_030008EC;
extern u8 *gUnk_03000924;

void sub_08005EE4(void);
u8 *sub_080064A0(u8 *p);
void sub_08002160();
void sub_08001FD8();
s32 sub_08040D94(u8 slot);
s32 sub_08040DCC(u8 slot);
u32 sub_08040E04(u8 id);
u8 sub_08038DF4(u32, u32, u32, u32, u32, u32);
u8 sub_08038BA4(u8);
s32 sub_08001CE0();
void sub_08039B64(u8 slot);
s32 sub_08001DBC();

static inline s32 tile(s32 a, s32 b)
{
    return ((((b >> 5) << (gUnk_030008E8 + 5)) + (b & 0x1f)) * 0x20) + ((a >> 5) * 0x400 + (a & 0x1f));
}

static inline void put(struct List *l, struct Pos *q)
{
    struct Ent *e = l->e;
    struct Ent *end = e + l->n;
    for (; e < end; e++) {
        s32 y = e->y + q->y;
        s32 x = e->x + q->x;
        gUnk_0807820C->map[tile(x, y)] = e->v;
    }
}

static inline void place(struct Hdr *h)
{
    u32 off = h->off + 0x20;
    u32 n = h->n;
    struct List **pl = &gUnk_030008DC;
    struct Pos *qq = &gUnk_030008C8;
    struct Ent *p = (struct Ent *)((u8 *)h + off);
    struct Ent *s = (*pl)->e;
    struct Ent *pe = p + n;
    for (; p < pe; p++, s++) {
        s32 y = p->y + qq->y;
        s32 x = p->x + qq->x;
        s32 t = tile(x, y);
        u16 *m;
        s->x = x;
        s->y = y;
        m = gUnk_0807820C->map;
        m += t;
        s->v = *m;
        *m = p->v;
    }
}

static inline void rect(struct Pos *pp, s32 w, s32 hg, s32 res)
{
    s32 x0;
    s32 y;
    do { x0 = pp->x; y = pp->y; } while (0);
    w += x0;
    hg += y;
    for (; y < hg; y++) {
        s32 k = (y << 6) + x0;
        s32 x = x0;
        for (; x < w; x++, k++)
            ((struct Gfx *)gUnk_0807820C)->map[k] = res;
    }
}

void sub_08005FA0(void)
{
    put(gUnk_030008DC, &gUnk_0807822C);
    sub_08005EE4();
    if (gUnk_03000934 == 0 && gUnk_03000928 <= 8) {
        u32 *pi = &gUnk_0300092C;
        struct Tab *tab; u32 idx;
        tab = gUnk_08078210;
        do { idx = *pi; } while (0);
        if (idx < tab->count) {
            u32 k; struct Hdr *h;
            idx *= 4;
            k = 0x108;
            asm("" : "+r"(k));
            h = *(struct Hdr **)((u8 *)tab + k + idx);
            if ((u32)(gUnk_030008D0 - 2) < 2) {
                struct Pos *pp = &gUnk_030008C8;
                asm("" : "+r"(tab));
                k = *(u32 *)((u8 *)tab + k + idx);
                if (k != 0) {
                    struct Ent *p = (struct Ent *)sub_080064A0((u8 *)k);
                    struct Ent *pe = p + ((struct Hdr *)k)->n;
                    for (; p < pe; p++) {
                        s32 pt[2];
                        pt[1] = p->y + pp->y;
                        pt[0] = p->x + pp->x;
                        sub_08002160(pt);
                    }
                }
            }
            if (gUnk_030008D0 == 1 || gUnk_030008D0 == 3)
                sub_08001FD8(&gUnk_030008C8, gUnk_0300092C);
            place(h);
            gUnk_030008DC->n = h->n;
        } else {
            if (gUnk_030008D0 == 2 && gUnk_030008EC >= 0) {
                s32 w = sub_08040D94(gUnk_030008EC);
                s32 hg = sub_08040DCC(gUnk_030008EC);
                s32 j;
                struct Pos *pp = &gUnk_030008C8;
                for (j = 0; j < hg; j++) {
                    s32 i;
                    for (i = 0; i < w; i++) {
                        s32 pt[2];
                        pt[0] = pp->x + i;
                        pt[1] = pp->y + j;
                        sub_08002160(pt);
                    }
                }
            }
            if (gUnk_030008D0 == 1) {
                struct Pos *pp;
                u8 id = sub_08038DF4(0x14, (u8)({ u32 *pj = &gUnk_0300092C; *pj - gUnk_08078210->count; }), -1,
                                     (u32)((pp = &gUnk_030008C8)->x << 19) >> 16, (u32)(pp->y << 19) >> 16, 0);
                u32 hh = sub_08040E04(id);
                s32 res = sub_08001CE0(pp, ((hh & 0xFF) << 7) | id | 0x8000, sub_08038BA4(hh));
                if (res >= 0) {
                    rect(pp, sub_08040D94(id), sub_08040DCC(id), res);
                } else {
                    sub_08039B64(id);
                    goto end;
                }
                {
                    s32 i;
                    for (i = 0; i < 3; i++)
                        sub_08001DBC(0, 0, 0, (u8)(*(u32 *)(gUnk_03000924 + i * 4 + 0x348) - 1));
                }
            }
        end:
            gUnk_030008DC->n = 0;
        }
    }
}
