#include "player.h"

struct Action {
    u8 pad_00[4];
    s16 x04;
};

extern u8 gUnk_03001990;

s32 sub_08002F14(s32, s32, s32, s32, s32 *);

u8 sub_080471CC(struct Player *p, struct Action *a)
{
    s32 pos[2];
    s16 *hb;
    s32 left, top, right, r;

    if (a->x04 < 0) {
        if (gUnk_03001990 & 4) {
            hb = (s16 *)p->x64;
            left = (s16)((p->x + hb[2]) >> 8) + a->x04;
            top = (p->y + hb[0]) >> 8;
            right = (s16)((p->x + hb[3]) >> 8) + a->x04;
            r = sub_08002F14(left, top, right, top + 8, pos);
            if (r != -5000) {
                p->y = pos[1] << 8;
                p->x = (pos[0] - 4) << 8;
                return 1;
            }
        }
    } else if (gUnk_03001990 & 8) {
        hb = (s16 *)p->x64;
        left = (s16)((p->x + hb[2]) >> 8) + 4;
        top = (p->y + hb[0]) >> 8;
        right = (s16)((p->x + hb[3]) >> 8) + 4;
        r = sub_08002F14(left, top, right, top + 8, pos);
        if (r != -5000) {
            p->y = pos[1] << 8;
            p->x = (pos[0] - 12) << 8;
            return 1;
        }
    }
    return 0;
}
