#include "player.h"
s32 sub_08002F14(s32, s32, s32, s32, s32 *);
s32 sub_08002B04(s32, s32, s32, s32, s32 *);
u8 sub_08049470(struct Player *p)
{
    s16 *h = (s16 *)p->x64;
    s32 left = (p->x + h[2]) >> 8;
    s32 right = (p->x + h[3]) >> 8;
    s32 top = (p->y + h[0]) >> 8;
    s32 bottom = top + 8;
    s32 out[2];
    s32 r = sub_08002F14(left, top, right, bottom, out);
    if (r == -5000) {
        r = sub_08002B04(left, top, right, bottom, out);
        if (r == -5000)
            return 1;
    }
    return 0;
}
