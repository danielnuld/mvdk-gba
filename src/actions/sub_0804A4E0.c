#include "player.h"

struct AnimFrame {
    u8 x00;
    u8 x01;
    u8 pad02[6];
    u32 x08;
    u8 pad0C[0x18];
};

extern u8 gUnk_03001A00;
extern u32 gUnk_03001968;

/* sub_0803DBF0's frame step; with gUnk_03001A00 clear, only for objects of type gUnk_03001968 or flagged 0x80 */
void sub_0804A4E0(struct Player *p)
{
    if (gUnk_03001A00 == 0 && gUnk_03001968 != p->x00 && !(p->x0C & 0x80))
        return;
    if (--p->x3C != 0)
        return;
    if (!(p->x5C & 0x40000000))
        p->x02++;
    if (p->x02 >= p->x03) {
        if (p->x0C & 8)
            p->x0C |= 4;
        if (((struct AnimFrame *)p->x88)->x08 & 4)
            p->x02 = 0;
        else
            p->x02 = p->x03 - 1;
        p->x0C |= 1;
    }
    p->x3C = ((struct AnimFrame *)p->x88)[p->x02].x01;
}
