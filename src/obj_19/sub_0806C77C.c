#include "player.h"

extern s16 gUnk_03001D58;
extern s16 gUnk_03001D5C;
extern s16 gUnk_03001D64;
extern s16 gUnk_03001D68;

void sub_0806C77C(struct Player *o)
{
    s16 *py;

    if (o->x00 == 0x87) {
        gUnk_03001D64 = (0x4000 - o->x) >> 6;
        py = &gUnk_03001D68;
    } else {
        gUnk_03001D58 = (o->x - 0x9000) >> 6;
        py = &gUnk_03001D5C;
    }
    *py = -((0xC400 - o->y) >> 6);
}
