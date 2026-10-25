#include "player.h"

extern u8 gUnk_03001990;
extern u8 gUnk_030019F4;
extern u8 gUnk_030019FC;

s32 sub_08002C3C(s32, s32, s32, s32, s32 *);

u8 sub_080493EC(struct Player *p)
{
    s16 *h;
    s32 out[2];

    if (p->x54 >= 0 && ((gUnk_03001990 & 1) || (gUnk_030019F4 & 1))) {
        h = (s16 *)p->x64;
        if (sub_08002C3C((p->x + h[2]) >> 8, (p->y + h[0]) >> 8, (p->x + h[3]) >> 8, ((p->y + h[0]) >> 8) + 4, out) != -5000) {
            p->y = out[1] << 8;
            gUnk_030019FC = 0;
            return 1;
        }
    }
    return 0;
}
