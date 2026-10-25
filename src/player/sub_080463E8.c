#include "player.h"

struct Action {
    u8 pad_00[0x4];
    s16 x04;
};

extern u8 gUnk_03001B68;
extern u8 gUnk_03001B64;
extern u8 gUnk_03001B50;
extern u8 gUnk_030019FC;
extern u8 gUnk_03001990;

s8 sub_08046210(struct Player *p, struct Action *a);

s8 sub_080463E8(struct Player *p, struct Action *a)
{
    if (gUnk_03001B68 && (!gUnk_03001B64 || !gUnk_03001B50)) {
        gUnk_030019FC = 0;
        if (p->x04 == 0x1C4 || p->x04 == 0x1C2)
            return sub_08046210(p, a);
        if (a->x04 < 0) {
            if (gUnk_03001990 & 4)
                return sub_08046210(p, a);
        } else {
            if (gUnk_03001990 & 8)
                return sub_08046210(p, a);
        }
    }
    return 0;
}
