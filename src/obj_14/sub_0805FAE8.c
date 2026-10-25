#include "player.h"

struct St {
    u16 a;
    u16 b;
    s32 state;
};

extern u8 gUnk_0300196C;
extern struct Player *gUnk_03001D10[];
extern struct St gUnk_03001D20[];
extern u16 gUnk_030005D0[];

#define BLK2(i, id, cond) \
    if (gUnk_03001D10[i]->x00 == id) { \
        s16 v = gUnk_03001D10[i]->x04; \
        if ((v == 0x31 || v == 0x35 || v == 6) && gUnk_03001D20[i].state == 1) { \
            if (gUnk_03001D10[i]->x04 == 6) { \
                gUnk_03001D10[i]->x = 0x7000; \
                gUnk_03001D10[i]->y = -0x2000; \
            } \
            gUnk_03001D20[i].b = 0; \
            gUnk_03001D20[i].a = 0; \
            gUnk_03001D20[i].state = 2; \
            gUnk_030005D0[i] = 0; \
        } else if (cond) { \
            gUnk_03001D20[i].b = 0; \
            gUnk_03001D20[i].a = 0; \
            gUnk_03001D20[i].state = 3; \
        } \
    }

#define RNG(i) ((u16)(gUnk_03001D10[i]->x04 - 0x13) < 2 && gUnk_03001D20[i].state == 2)
#define BLK(i, id) BLK2(i, id, RNG(i))

void sub_0805FAE8(void)
{
    if (gUnk_0300196C != 1) {
        BLK(0, 0xB2)
    }
    if (gUnk_0300196C != 2) {
        BLK(1, 0xB4)
    }
    if (gUnk_0300196C != 3) {
        BLK2(2, 0xB6, gUnk_03001D10[2]->x04 == 0x14 || (gUnk_03001D10[2]->x04 == 0x13 && gUnk_03001D20[2].state == 2))
    }
}
