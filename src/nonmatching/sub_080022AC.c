/* NONMATCHING: registers/spills. ROM: pt in r8, size in ip, br in sb, wl in sl, hl spilled to sp+0x24 (frame 0x28); each of the br/bt/bb clamps compares and stores a copy (adds r1, rX, #0) while the original stays live for the centre maths (bt r3, bb r4, cx/cy in r6/r7). Inline min/max helpers do not give the copy
 * Round 7: block-scoped copies (t = bt), compare-assign forms, re-reading box[1], and setmin/setmax inlines (value, pointer, cur-first params) all give the same 88; a volatile hl changes the frame only. */
#include "global.h"

s32 sub_080022AC(s32 *box, s32 *pt, u16 *size, s32 *out)
{
    s32 u[4];
    s32 w[4];
    s32 x, y, r, b;
    s32 bl, bt, br, bb;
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
    br = box[2];
    if (br > u[2])
        u[2] = br;
    bt = box[1];
    if (bt < u[1])
        u[1] = bt;
    bb = box[3];
    if (bb > u[3])
        u[3] = bb;
    if (u[2] - u[0] < wl && u[3] - u[1] < hl) {
        cx = pt[0] + size[0] * 4;
        cy = pt[1] + size[1] * 4;
        dx = cx - (box[0] + (br - box[0]) / 2);
        out[0] = dx;
        dy = cy - (bt + (bb - bt) / 2);
        out[1] = dy;
        return dx * dx + dy * dy;
    }
    return 0x7FFFFFFF;
}
