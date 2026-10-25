#include "player.h"

extern u8 gUnk_03001990;
extern u8 gUnk_030019C0[];

void sub_0802BC64(u8, u32);

u8 sub_08047BAC(struct Player *p)
{
    s16 i;

    if (p->x35 != 0) {
        if (gUnk_03001990 & 0x10) {
            sub_0802BC64(p->x35 - 1, 2);
            p->x35 = 0;
            return 1;
        }
        for (i = 0; i < 10; i++) {
            if (gUnk_030019C0[i] & 0x10) {
                sub_0802BC64(p->x35 - 1, 2);
                p->x35 = 0;
                return 1;
            }
        }
    }
    return 0;
}
