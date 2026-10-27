/* NONMATCHING: the four box values must be reload spills at sp+0x14..0x20 (xs at sp+0, buf1 sp+8, buf2 sp+0x10); ROM global alloc gives them no register (x30/x32 sit in r6/r5 in block 0, r7 is the reload reg), ours puts left/right/bottom in r7/r6/r5 and x30 in ip. xs[1] used directly (ROM keeps sp in r4) is closer than a yp = &xs[1] pointer. A s32 box[4] array lands at sp+0 */
/* Round 9: a struct/array box (declared first, or in an inner block after taking &xs) always lands at sp+0; four
 * address-taken scalars via a static inline are purged back to registers (same code as plain); do-while(0) nesting
 * (1-4 levels) on any statement and explicit x30/x32/hb locals do not spill them. The ROM pattern (dead store of top,
 * reloads only after the call, CSE reuse before it) looks like memory locals whose address escapes. */
#include "global.h"

struct HB {
    s16 top;
    s16 bottom;
    s16 left;
    s16 right;
};

struct Obj44 {
    u8 pad_00[0x20];
    s32 x;
    s32 y;
    u8 pad_28[8];
    s16 x30;
    s16 x32;
    u8 pad_34[0x30];
    struct HB *hb;
};

struct Tile {
    u8 pad[4];
    u8 type;
};

struct Tile *sub_08002390(s32 *a, s32 *b, s32 *c);

u8 sub_080044CC(struct Obj44 *o)
{
    s32 xs[2];
    s32 buf1[2];
    s32 buf2;
    s32 left, top, right, bottom;
    struct Tile *t;
    u32 ty;
    s32 *yp;

    left = (o->x + o->hb->left + o->x30) >> 8;
    top = (o->y + o->hb->top + o->x32) >> 8;
    right = (o->x + o->hb->right + o->x30) >> 8;
    bottom = (o->y + o->hb->bottom + o->x32) >> 8;
    xs[1] = top;
    for (; xs[1] < bottom; xs[1] += 8) {
        for (xs[0] = left; xs[0] < right; xs[0] += 8) {
            t = sub_08002390(xs, buf1, &buf2);
            ty = t->type;
            if ((u8)(ty - 0x15) <= 1 || ty == 0x22 || ty == 0x27)
                return 1;
        }
    }
    return 0;
}
