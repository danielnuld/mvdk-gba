#include "player.h"

struct Action {
    u8 pad_00[0x4];
    s16 x04;  /* direction: 0, < 0 (left), > 0 (right) */
};

extern u8 gUnk_03001990;

s32 sub_08002B04(s32 x1, s32 y1, s32 x2, s32 y2, s32 *out);

u8 sub_080470A4(struct Player *p, struct Action *a)
{
    s32 out[2];
    s16 *hb;
    s32 r;
    s32 left, top, right;

    if (a->x04 == 0) {
        hb = (s16 *)p->x64;
        left = (p->x + hb[2]) >> 8;
        top = (p->y + hb[0]) >> 8;
        right = (p->x + hb[3]) >> 8;
        r = sub_08002B04(left, top, right, top + 3, out);
        if (r == -5000)
            return 0;
        return 1;
    } else if (a->x04 < 0) {
        if (!(gUnk_03001990 & 4))
            return 0;
        hb = (s16 *)p->x64;
        left = (s16)((p->x + hb[2]) >> 8);
        top = (p->y + hb[0]) >> 8;
        right = (s16)((p->x + hb[3]) >> 8);
        r = sub_08002B04(left, top, right, top + 8, out);
        if (r == -5000)
            return 0;
        if ((out[0] - 12) << 8 > p->x)
            return 0;
        p->y = out[1] << 8;
        p->x = (out[0] - 12) << 8;
        return 1;
    } else {
        if (!(gUnk_03001990 & 8))
            return 0;
        hb = (s16 *)p->x64;
        left = (s16)((p->x + hb[2]) >> 8) + 4;
        top = (p->y + hb[0]) >> 8;
        right = (s16)((p->x + hb[3]) >> 8) + 4;
        r = sub_08002B04(left, top, right, top + 8, out);
        if (r == -5000)
            return 0;
        if ((out[0] - 12) << 8 < p->x)
            return 0;
        p->y = out[1] << 8;
        p->x = (out[0] - 12) << 8;
        return 1;
    }
}
