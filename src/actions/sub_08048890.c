#include "player.h"

s32 sub_08002580(s32 x, s32 y, s32 w, s32 h, s32 *a, s32 *b, s32 *c, u8 layer);

u8 sub_08048890(struct Player *p)
{
    s32 r0, r1, r2;

    if (p->x32 == 0
        || sub_08002580(p->x + ((s16 *)p->x64)[2] - 0x100, p->y + p->x32 + ((s16 *)p->x64)[1],
                        ((s16 *)p->x64)[3] - ((s16 *)p->x64)[2], 0x100, &r0, &r1, &r2, 8) != 0)
        return 0;
    p->y -= p->x32;
    return 1;
}
