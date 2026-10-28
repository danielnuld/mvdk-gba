/* Register-shape tricks (code-free, listed in tools/agents/tricks.txt): d0/d1 dummies keep r6/r7 busy until the
 * tail (pt/size/wl/hl/out go to r8/ip/sl/stack), e keeps r0 busy at the birth of box[3] - box[1], the label makes
 * dx/dy global pseudos, the asm uses set global priorities. */
#include "global.h"

s32 sub_080022AC(s32 *box, s32 *pt, u16 *size, s32 *out)
{
    s32 u[4];
    s32 w[4];
    s32 x, y, r, b;
    s32 bl;
    s32 wl, hl;
    s32 dx, dy, cx, cy;
    u32 d0, d1;

    do { do { do { asm("" : "=l"(d0), "=l"(d1)); } while (0); } while (0); } while (0);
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
    do { do { if (box[1] < u[1]) u[1] = box[1]; } while (0); } while (0);
    do { if (box[3] > u[3]) u[3] = box[3]; } while (0);
    if (u[2] - u[0] < wl && u[3] - u[1] < hl) {
        do { do { do { asm("" :: "l"(d0), "l"(d1)); } while (0); } while (0); } while (0);
        cx = pt[0] + size[0] * 4;
        cy = pt[1] + size[1] * 4;
        dx = cx - (box[0] + (box[2] - box[0]) / 2);
        out[0] = dx;
        { s32 h; u32 e; do { asm("" : "=l"(e)); } while (0); h = box[3] - box[1]; asm("" :: "l"(e), "l"(e), "l"(e)); dy = cy - (box[1] + h / 2); }
        asm("" :: "X"(&&L)); L: ;
        asm("" :: "r"(cx)); asm("" :: "r"(cx)); asm("" :: "r"(cy)); 
        out[1] = dy;
        return dx * dx + dy * dy;
    }
    return 0x7FFFFFFF;
}
