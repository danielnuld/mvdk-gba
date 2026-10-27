/* NONMATCHING: 12 diff lines (was 32): only off's register. Wrapping the two `l + off` / `r + off` stores in do { } while (0) fixes hb r6 / r4 / r5. Left: off gets r1 and the left sum r0 (ROM: off r0, sum r1). off is global (set in both arms), the sums are local and local-alloc runs first, so the sum always takes r0; the ROM's off must be local to the join block somehow. Tried: ternary, off reused as d, a block copy o = off, if (d > 0) without off = d, do/while around the if/else, operand orders. */
#include "player.h"

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

u32 sub_080066FC(struct Box *, s32, s32, s32);

u8 sub_0804F2B4(struct Player *p, u8 right)
{
    struct Box box;
    s16 *hb;
    s32 d;
    s32 off;
    s32 l;
    s32 r;
    s32 t;

    d = 0x500;
    if (!right)
        d = -0x500;
    hb = (s16 *)p->x64;
    box.left = l = p->x + hb[2];
    box.top = t = p->y + hb[0];
    box.right = r = l + (hb[3] - hb[2]);
    box.bottom = t + 0x100;
    off = d;
    if (off > 0)
        off = 0x800;
    else
        off = -0x800;
    do { box.left = l + off;
    box.right = r + off; } while (0);
    box.bottom = p->y + hb[1];
    sub_080066FC(&box, 0, 0x100, 0);
    return 0;
}
