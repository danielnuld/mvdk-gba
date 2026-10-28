/* NONMATCHING: structure follows the ROM (sibling sub_08003EBC: put/fill/mark inlines); left: register allocation (ROM keeps
 * the gUnk_0807820C value in r7, fl in r6, the block in r5; ours r4/r7/r6), spill slots (frame 0x4C vs 0x48: the ROM
 * shares sp+0x44 between four spills) and the second paint of the else arm (ROM: fl + 1 in place in r6, 0x1F hoisted
 * into r6, end spilled; ours: a new register for fl + 1, 0x1F rematerialized). Round 10: not reworked (time); the map lookup has the same &gUnk_0807820C/value register
 * swap that sub_0802C31C fixed with a function-scope `struct Tbl **pt = &gUnk_0807820C` and an index variable
 * reused across lookups (`GetTile(j = row * 64 + (ii = i))`): try those first.
 * Round 14 (400 -> 350): `asm("" :: "r"(a))` before `if (a->kind == 3)` raises the global priority of a (1.71 -> 1.81,
 * above the fill w pseudo 237), so a gets r5 as in the ROM. Left: fl (89, prio 0.88) loses r6 to the else-arm put end
 * (289, 0.91: fl is live until fl + 1, computed after end is set), so fl r7 / value r6 (ROM fl r6, value r7, end
 * evicted to sp+0x44); an asm on fl after `b = TAB(fl)` fixes value r7 but swaps fl/c (342); pt = &gUnk_0807820C forms
 * 420-518; fl++ / ++fl forms: no change; mark y_/x_ order variants worse; greedy asm insertion: only uninitialised-use junk.
 * Round 15: asm("") fillers before the loop of the else-arm put (a putF copy): 4+ fillers put fl (89) above end (289)
 * but then the gUnk_0807820C value (75, prio 0.833) takes r6 before fl (fl r7): fl > 75 > 289 needs fl's live <= 53
 * and end's >= 37, impossible with fillers live over both. 350-354.
 * Round 16: the ROM computes fl + 1 inside the else arm's first put, after its end pointer (`adds r6, #1; str r6,
 * [sp, #0x34]` before the loop test): a putI inline copy taking fl as a parameter, `f++` after end, returning f into a
 * block-local f2 used for TAB(f2): 350 -> 306 (register-normalised 12 -> 8). Left: f and f2 are two spilled pseudos
 * (frame 0x50, an extra ldr/str copy after the loop) and the increment comes before loop.c's hoisted `mov r8, r2`
 * (ROM after it, as if the increment were hoisted out of the loop too). Tried: fl = putI(...) in place (388), out
 * pointer *pf = f + 1 (308), f++ in the for init, put(b = TAB(fl++), ...) (352: increment right after the TAB load).
 * Round 18 (unchanged, 306 raw / 8 normalised): the ROM's `adds r6, #1` sits after the loop-hoisted invariants, so
 * fl + 1 was probably written inside the first put loop of the else arm (loop.c hoists it in body order); no
 * code-free way found to put it there (an asm use inside the loop keeps it live in a register over the loop).
 * Round 19 (306 -> 242 raw, normalised 8 -> 2): the else arm's first put is putD: a copy of put with a dead
 * `f2 = f + 1` (f2 otherwise unused) at the end of the loop body and an asm("") filler before the store; the
 * later put uses TAB(fl + 1) directly. PRE/loop.c hoist fl + 1 to the preheader end after the PRE copies (ROM
 * `mov r8, r2; adds r6, #1; str r6, [sp]`), the post-loop occurrence is redundant and folds into the TAB load, so
 * fl dies at the add (2-operand form) and there is one spilled pseudo; the filler lengthens the put end pointer
 * (prio 0.909 -> 0.882, below fl) so fl keeps r6 and end is spilled as in the ROM. Left: the second (n) loop's
 * registers (ROM fl r6 / a r5 / value r3 / 0x1F r6, ours r3 / r1 / r4 / r7) and the spill-slot order (ROM gives
 * fl + 1 sp+0x34 below the outer-loop slots and shares sp+0x44 among four reload spills; ours one more slot).
 */
#include "global.h"

struct XY {
    s32 x;
    s32 y;
};

struct Rec {
    u16 tile;
    u16 x02;
    s16 x;
    s16 y;
};

struct Blk {
    u16 w;
    u16 h;
    u8 type;
    u8 pad_05[5];
    u8 kind;
    u8 pad_0B[4];
    u8 x0F;
    u8 pad_10[8];
    u16 count;
    u8 pad_1A[2];
    u16 off;
};

struct Cell {
    u8 pad_00[0xC];
    u16 id;
    u8 x0E : 7;
    u8 x0E7 : 1;
    u8 x0F;
};

struct Level {
    u8 pad_00[0x400C];
    u16 x400C[0x1000];
    u16 map[0x1000];
    u8 pad_800C[0x4000];
    u32 xC00C;
};

struct Tab {
    u8 pad_00[0x108];
    struct Blk *p[1];
};

extern u8 *gUnk_0807820C;
extern u8 *gUnk_08078210;
extern s16 gUnk_03001720;
extern s16 gUnk_0300170C;
extern u8 gUnk_030008E8;
extern u8 gUnk_030009EC;
extern u16 gUnk_03000E60;

void sub_08001BA4(struct XY *xy, struct Blk *b);
struct Rec *sub_080064A0(struct Blk *b);
void sub_080316D0(s32 a);
void sub_08031714(void);
void sub_080314D8(s32 a);

#define TAB(n) (((struct Tab *)gUnk_08078210)->p[n])

static inline void put(struct Blk *b, struct XY *q, u32 off)
{
    u16 *dst = (u16 *)(gUnk_0807820C + off);
    struct Rec *r = (struct Rec *)((u8 *)b + (b->off + 0x20));
    struct Rec *end = r + b->count;
    for (; r < end; r++) {
        s32 y_ = r->y + q->y;
        s32 x_ = r->x + q->x;
        dst[((((y_ >> 5) << (gUnk_030008E8 + 5)) + (y_ & 0x1F)) << 5) + (((x_ >> 5) << 10) + (x_ & 0x1F))] = r->tile;
    }
}

static inline void putD(struct Blk *b, struct XY *q, u32 off, u32 f)
{
    u16 *dst = (u16 *)(gUnk_0807820C + off);
    struct Rec *r = (struct Rec *)((u8 *)b + (b->off + 0x20));
    struct Rec *end = r + b->count;
    u32 f2;
    for (; r < end; r++) {
        s32 y_ = r->y + q->y;
        s32 x_ = r->x + q->x;
        asm("");
        dst[((((y_ >> 5) << (gUnk_030008E8 + 5)) + (y_ & 0x1F)) << 5) + (((x_ >> 5) << 10) + (x_ & 0x1F))] = r->tile;
        f2 = f + 1;
    }
}

static inline void fill(struct Blk *b, struct XY *q, u32 off)
{
    s32 w = b->w;
    s32 h = b->h;
    u16 *dst = (u16 *)(gUnk_0807820C + off);
    u16 v = gUnk_03000E60;
    s32 x, y;

    h += q->y;
    w += q->x;
    for (y = q->y; y < h; y++)
        for (x = q->x; x < w; x++)
            dst[((((y >> 5) << (gUnk_030008E8 + 5)) + (y & 0x1F)) << 5) + (((x >> 5) << 10) + (x & 0x1F))] = v;
}

static inline void mark(struct Blk *a, struct XY *q, u16 v, u16 z)
{
    struct Rec *r = sub_080064A0(a);
    struct Rec *end = r + a->count;
    for (; r < end; r++) {
        u16 t = v;
        s32 y_, x_;
        if (r->y == 0)
            t = z;
        y_ = r->y + q->y;
        x_ = r->x + q->x;
        y_ = (y_ << 6) + x_;
        ((struct Level *)gUnk_0807820C)->x400C[y_] = t;
    }
}

s32 sub_080035C0(u8 flag)
{
    s16 w, i, j, h;
    struct XY xy;
    struct XY xy2;
    u32 id;
    s32 k;
    s32 ret;
    s16 n;

    w = gUnk_03001720 >> 3;
    h = gUnk_0300170C >> 3;
    sub_080316D0(-1);
    ret = 0;
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            k = (j << 6) + i;
            id = ((struct Level *)gUnk_0807820C)->map[k];
            if (id != 0) {
                struct Cell *c = (struct Cell *)(gUnk_0807820C + (id - 1) * 4);
                u32 fl = c->id;
                struct Blk *a = TAB(fl - 1);

                if (fl & 0x8000)
                    continue;
                if (a->x0F == 0)
                    continue;
                xy.x = c->x0E;
                xy.y = c->x0F;
                asm("" :: "r"(a));
                if (a->kind == 3) {
                    if (a->x0F - 8 != flag) {
                        struct XY *q = &xy;
                        u16 v;
                        u16 z;

                        if (a->type == 0x18)
                            v = 0x4A08;
                        else if (a->type == 0x19)
                            v = 0x4A09;
                        else if (a->type == 0x1A)
                            v = 0x4A0A;
                        z = 0x10;
                        mark(a, q, v, z);
                    } else {
                        struct XY *q = &xy;
                        u16 v = 0x20B;
                        u16 z = 0;
                        mark(a, q, v, z);
                    }
                } else if (a->x0F == flag) {
                    put(a, &xy, 0x800C);
                    fill(a, &xy, 0xA00C);
                    sub_08001BA4(&xy, a);
                } else {
                    struct Blk *b = TAB(fl);

                    putD(b, &xy, 0xA00C, fl);
                    fill(b, &xy, 0x800C);
                    b = TAB(fl + 1);
                    put(b, &xy, 0x800C);
                    sub_08001BA4(&xy, b);
                }
            }
        }
    }
    for (n = 0; n < ((struct Level *)gUnk_0807820C)->xC00C; n++) {
        u8 *g = gUnk_0807820C;
        struct Cell *c = (struct Cell *)(g + n * 4);
        u32 fl = c->id;
        struct Blk *a;

        if (fl == 0)
            continue;
        if (fl & 0x8000)
            continue;
        fl--;
        a = TAB(fl);
        if (a == 0)
            continue;
        if (a->kind != 3)
            continue;
        if (a->x0F <= 8)
            continue;
        xy2.x = c->x0E;
        xy2.y = c->x0F;
        if (a->x0F - 8 != flag)
            put(a, &xy2, 0x800C);
        else
            put(TAB(fl + 2), &xy2, 0xA00C);
    }
    sub_08031714();
    sub_080314D8(-1);
    gUnk_030009EC = 1;
    return ret;
}
