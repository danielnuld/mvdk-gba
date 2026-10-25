#include "player.h"

struct St {
    u16 a;
    u16 b;
    s32 state;
};

extern struct St gUnk_03001D20[];
extern u16 gUnk_030005D0[];

void sub_08060E2C(u16 id)
{
    gUnk_03001D20[id].b = 0;
    gUnk_03001D20[id].a = 0;
    gUnk_03001D20[id].state = 2;
    gUnk_030005D0[id] = 0;
}
