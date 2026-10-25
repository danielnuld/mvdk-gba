#include "player.h"

struct Action {
    u8 pad00[0x6];
    u8 x06;
    u8 pad07;
    s16 x08;
};

extern u8 gUnk_03001950;
extern u8 gUnk_0300198C;

u8 sub_08047EB0(struct Player *p, struct Action *a)
{
    u16 type;
    struct Player *o;

    if (p->x4C != -1 && (p->x5C & (a->x06 % 16)) && (type = (o = &gPlayer[p->x4C])->x00) == a->x08) {
        if (type != 4)
            return 1;
        if (p->x3D == gUnk_03001950) {
            if (gUnk_0300198C == 0) {
                gUnk_0300198C = 0xD;
                return 1;
            }
        } else
            p->x4C = -1;
    }
    return 0;
}
