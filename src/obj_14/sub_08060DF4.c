#include "player.h"

struct St {
    u16 a;
    u16 b;
    s32 state;
};

extern struct St gUnk_03001D20[];

void sub_08060DF4(void)
{
    u8 i;

    for (i = 0; i < 3; i++) {
        gUnk_03001D20[i].b = 0;
        gUnk_03001D20[i].a = 0;
        gUnk_03001D20[i].state = 0;
    }
    gUnk_03001D20[0].b = 0;
    gUnk_03001D20[0].a = 0;
    gUnk_03001D20[0].state = 1;
}
