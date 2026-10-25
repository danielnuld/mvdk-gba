#include "player.h"

extern s8 gUnk_03000B80;
extern struct Player *gUnk_03001998;

u8 sub_08048C28(struct Player *p)
{
    s32 d;

    if (gUnk_03000B80 == 1 && (p->y >> 8) == ((s32)gUnk_03001998->x14 >> 8)) {
        d = ((p->x >> 8) + (((u8 *)p->x84)[1] >> 1))
            - ((gUnk_03001998->x >> 8) + (((u8 *)gUnk_03001998->x84)[1] >> 1));
        if (d < 0)
            d = -d;
        if (d <= 1) {
            p->x -= 0x1000;
            p->y -= 0x2000;
            return 1;
        }
    }
    return 0;
}
