#include "player.h"

struct AnimFrame {
    u8 x00;
    u8 x01;
    u8 pad02[6];
    u32 x08;
    u8 pad0C[0x18];
};

extern u32 gUnk_03001A1C;
extern u32 gUnk_03001968;
extern u32 gUnk_03001938;

void sub_0803DBF0(struct Player *p)
{
    u32 f = gUnk_03001A1C;
    u8 t;

    if ((f & 0x908) && !(p->x0C & 0x80))
        return;
    if (f & 0x101000) {
        if (p->x3D != gUnk_03001968 && !(p->x0C & 0x80))
            return;
        if (p->x00 == 0 && (gUnk_03001938 & 0x2000))
            return;
        t = --p->x3C;
        if (t != 0)
            return;
        if (!(p->x5C & 0x40000000))
            p->x02++;
        if (p->x02 >= p->x03) {
            if (p->x0C & 8)
                p->x0C |= 4;
            if (((struct AnimFrame *)p->x88)->x08 & 4)
                p->x02 = t;
            else
                p->x02 = p->x03 - 1;
            p->x0C |= 1;
        }
    } else {
        t = --p->x3C;
        if (t != 0)
            return;
        if (!(p->x5C & 0x40000000))
            p->x02++;
        if (p->x02 >= p->x03) {
            if (p->x0C & 8)
                p->x0C |= 4;
            if (((struct AnimFrame *)p->x88)->x08 & 4)
                p->x02 = t;
            else
                p->x02 = p->x03 - 1;
            p->x0C |= 1;
        }
    }
    p->x3C = ((struct AnimFrame *)p->x88)[p->x02].x01;
}
