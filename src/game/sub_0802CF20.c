#include "player.h"

extern u8 gUnk_03000D84;
extern struct Player *gUnk_030019AC;
extern s32 gUnk_03000D54;

u8 sub_0802CF20(struct Player *p)
{
    if (gUnk_03000D84 == 4) {
        if (p->x3D == gUnk_030019AC->x43) {
            gUnk_030019AC->y = (gUnk_030019AC->y + 0x400) & 0xFFFFFF00;
            gUnk_030019AC->x43 = 0xFF;
        }
        p->y = gUnk_03000D54;
        return 1;
    }
    return 0;
}
