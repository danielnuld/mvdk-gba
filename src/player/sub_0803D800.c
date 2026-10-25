#include "player.h"

struct FrameData {
    u8 x00[0x18];
    u16 *speedX;
    u16 *speedY;
};

extern u8 gUnk_03001990;

void sub_0803D800(struct Player *obj)
{
    if ((obj->x60 & 0x100) && !(obj->x0C & 0x30) && obj->x54 > 10 && (gUnk_03001990 & 4))
        obj->x0C |= 0x10;
    if ((obj->x60 & 0x200) && !(obj->x0C & 0x30) && obj->x54 > 10 && (gUnk_03001990 & 8))
        obj->x0C |= 0x20;

    if (obj->x0C & 0x10)
        obj->x30 = -(((struct FrameData *)obj->x84)->speedX[obj->x08] << 8);
    else if (!(obj->x0C & 0x20)) {
        if (obj->x60 & 0x300)
            obj->x30 = 0;
        else if ((s8)obj->x40 == 0)
            obj->x30 = -(((struct FrameData *)obj->x84)->speedX[obj->x08] << 8);
        else
            obj->x30 = ((struct FrameData *)obj->x84)->speedX[obj->x08] << 8;
    } else
        obj->x30 = ((struct FrameData *)obj->x84)->speedX[obj->x08] << 8;
    obj->x32 = -(((struct FrameData *)obj->x84)->speedY[obj->x08] << 8);
    obj->x50 += obj->x32;
}
