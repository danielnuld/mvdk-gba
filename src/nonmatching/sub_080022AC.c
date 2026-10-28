/* NONMATCHING: registers (32 diff lines, was 50). Round 11: an empty `asm("" :: "r"(y))` before bl = box[0] gives the
 * ROM's hl spill to sp+0x24 (frame 0x28). Left: box[1]/box[3] in r7/r6 and cx/cy in r3/r4 (ROM r3/r4 and r6/r7);
 * cx/cy are local pseudos here. Tried on top: asm uses of cx/cy (before/after the label: worse), named box[1]/box[3]
 * temps with asm uses, do-while on the box[1] clamp. Round 10: a code-free block boundary (address-taken label
 * `asm("" :: "X"(&&L)); L:` before out[1] = dy, the trick that matched sub_08042580) makes dx/dy global pseudos and
 * gives the ROM's whole tail (out reloaded twice, the dy*dy copy). Left: ROM spills hl to sp+0x24 (frame 0x28) and
 * keeps box[1]/box[3] in r3/r4, cx/cy in r6/r7; ours hl r3, box[1]/box[3] r7/r6, cx/cy r3/r4. No effect with the
 * label: do-while 0-3 levels on the box[1]/box[3] clamps, wl/hl/cx declaration orders; the label before cx/dx/out[0]
 * is worse. Round 9: box[1]/box[3] re-read in the clamps (gcse copies ldr r3; adds r1, r3, #0); do-while(0) around
 * the box[3] clamp. Earlier: block-scoped copies, compare-assign forms, setmin/setmax inlines, volatile hl.
 * Round 12: greedy search of empty asm uses (cx, cy, dx, x, hl, wl) and a second address-taken label at every statement
 * boundary: nothing below 32; a label after cy (cx/cy global) plus greedy asm uses: 48 at best.
 * Round 13: (-dg) cx/cy are global pseudos allocated before box[1]/box[3] (priority 0.5 vs 0.18); ROM order needs
 * box1/box3 first. Named b1/b3 temps (read before or after the clamps) with 0-8 asm uses each: 32 at best (38-52);
 * asm uses of cx/cy after L (66-86); a second address-taken label between cx and cy (worse).
 * Round 14: -dg: cx/cy are local here (local-alloc gives them r3/r4 first, so box1/box3 conflict with r0-r4: r6/r7).
 * In the ROM they must be globals with priority below box1 (2/live ~0.15). A label right after cy does that (box1/box3
 * r4/r3) but changes the gcse of the box reads (72-80). Unchanged.
 * Round 15: address-taken labels at every subset (1-3) of the tail statement boundaries (cx, cy, dx, out[0], dy,
 * out[1]): 32 at best (the current one); a label after cy plus 0-3 do-while(0) levels on each box[1]/box[3] clamp,
 * with/without the out[1] label: 68+ (cx/cy global but hl is no longer spilled and size moves to r7).
 */
#include "global.h"

s32 sub_080022AC(s32 *box, s32 *pt, u16 *size, s32 *out)
{
    s32 u[4];
    s32 w[4];
    s32 x, y, r, b;
    s32 bl;
    s32 wl, hl;
    s32 dx, dy, cx, cy;

    x = pt[0];
    u[0] = x;
    r = x + size[0] * 8;
    u[2] = r;
    y = pt[1];
    u[1] = y;
    b = y + size[1] * 8;
    u[3] = b;
    wl = (r - x) + box[2] - box[0];
    hl = (b - y) + box[3] - box[1];
    asm("" :: "r"(y));
    bl = box[0];
    if (bl < x)
        u[0] = bl;
    if (box[2] > u[2])
        u[2] = box[2];
    if (box[1] < u[1])
        u[1] = box[1];
    do { if (box[3] > u[3])
        u[3] = box[3]; } while (0);
    if (u[2] - u[0] < wl && u[3] - u[1] < hl) {
        cx = pt[0] + size[0] * 4;
        cy = pt[1] + size[1] * 4;
        dx = cx - (box[0] + (box[2] - box[0]) / 2);
        out[0] = dx;
        dy = cy - (box[1] + (box[3] - box[1]) / 2);
        asm("" :: "X"(&&L)); L: ;
        out[1] = dy;
        return dx * dx + dy * dy;
    }
    return 0x7FFFFFFF;
}
