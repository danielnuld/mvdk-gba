#include "player.h"

extern struct Player *gUnk_030019AC;
void sub_08071990(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);

u8 sub_08049EC8(struct Player *p, void *a)
{
    if (p->x4C == 0 && (u16)(gUnk_030019AC->x04 - 0xF4) <= 0x2B) {
        sub_08071990(0x75, 8, 0x10, 0x40, 0, 0x80, 0);
        return 1;
    }
    return 0;
}
