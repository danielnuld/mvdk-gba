#include "player.h"

extern u8 gUnk_03001990;
extern u8 gUnk_03001B68;
extern u8 gUnk_03001B64;

s32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 d);

u8 sub_08049C3C(struct Player *p)
{
    s32 a, b, c;

    if (gUnk_03001990 & 1) {
        if (gUnk_03001B68 != 0) {
            if (p->boxTop > gPlayer[gUnk_03001B64].boxTop)
                return 1;
        } else {
            s16 *box = (s16 *)p->x64;
            if (sub_08002580(p->x + box[2], p->y + 0x600, box[3] - box[2], 0x100, &a, &b, &c, 0))
                return 1;
        }
    }
    return 0;
}
