#include "player.h"

extern u16 *gUnk_03001A54;
extern u32 gUnk_03001958;
extern u32 gUnk_03001A1C;

u8 sub_08048A7C(struct Player *p)
{
    u8 slot = p->x3D;

    if (gUnk_03001A54[slot] == 0) {
        if (slot == gUnk_03001958)
            gUnk_03001A1C &= ~7;
        return 1;
    }
    return 0;
}
