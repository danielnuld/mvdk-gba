/* NONMATCHING: registers/spills only (ROM spills the height limit and keeps the box in r8/ip, frame 0x28 vs 0x24) */
#include "global.h"

s32 sub_080022AC(s32 *box, s32 *pt, u16 *size, s32 *out)
{
    s32 u[4];
    s32 w[4];
    s32 x, y, r, b;
    s32 bl, bt, br, bb;
    s32 wl, hl;
    s32 d;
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
    d = 0x7FFFFFFF;
    if (u[2] - u[0] < wl && u[3] - u[1] < hl) {
        cx = pt[0] + size[0] * 4;
        cy = pt[1] + size[1] * 4;
        dx = cx - (box[0] + (br - box[0]) / 2);
        out[0] = dx;
        dy = cy - (bt + (bb - bt) / 2);
        out[1] = dy;
        d = dx * dx + dy * dy;
    }
    return d;
}
