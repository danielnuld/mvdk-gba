/* NONMATCHING: registers/spills. Round 9: box[1]/box[3] re-read in the clamps and the centre maths (no bt/bb
 * locals) gives the ROM gcse copies (ldr r3; adds r1, r3, #0); do-while(0) around the box[3] clamp: 88 -> 66.
 * Left: ROM keeps box[1]/box[3] in r3/r4 and cx/cy in r6/r7 (ours swapped), and spills hl to sp+0x24 (frame 0x28,
 * ours 0x24 with hl in r3). Earlier: block-scoped copies, compare-assign forms, setmin/setmax inlines, volatile hl. */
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
        out[1] = dy;
        return dx * dx + dy * dy;
    }
    return 0x7FFFFFFF;
}
