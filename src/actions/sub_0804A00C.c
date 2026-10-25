#include "player.h"

extern u8 gUnk_03001A50;

u8 sub_0804A00C(struct Player *p)
{
    if (gUnk_03001A50 == 4) {
        if (p->x32 < 0)
            p->y += 0x700;
        p->y = (p->y & ~0x7FF) - 0x100;
        return 1;
    }
    return 0;
}
