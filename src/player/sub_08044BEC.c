#include "player.h"

extern u8 gUnk_03001B68;

u8 sub_08044B10(struct Player *p);
s32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 d);

u8 sub_08044BEC(struct Player *p)
{
    s32 a, b, c;

    if (gUnk_03001B68 != 0) {
        if (sub_08044B10(p))
            return 1;
    } else if (!sub_08002580(p->x + ((s16 *)p->x64)[2] + 0xC00, p->y + ((s16 *)p->x64)[1] - 0x800,
                             ((s16 *)p->x64)[3] - ((s16 *)p->x64)[2], 0x100, &a, &b, &c, 0)
               && !sub_08002580(p->x + ((s16 *)p->x64)[2] - 0xC00, p->y + ((s16 *)p->x64)[1] - 0x800,
                                ((s16 *)p->x64)[3] - ((s16 *)p->x64)[2], 0x100, &a, &b, &c, 0)) {
        p->y &= ~0xFF;
        p->x32 = 0;
        return 1;
    }
    return 0;
}
