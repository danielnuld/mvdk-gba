#include "player.h"

struct OamBits {
    u32 y:8;
    u32 affine:2;
    u32 objMode:2;
    u32 mosaic:1;
    u32 bpp:1;
    u32 shape:2;
    u32 x:9;
    u32 unused:3;
    u32 hflip:1;
    u32 vflip:1;
    u32 size:2;
};

struct Frame {
    u8 x00;
    u8 x01;
    s8 x02;
    u8 x03;
    u8 pad[0x20];
};

#define OAM(p) ((struct OamBits *)&(p)->oam)

/* restarts the object's animation where it stands (+18/+1C = x/y, speeds and timers cleared) */
void sub_0804A424(struct Player *p)
{
    p->x18 = p->x;
    p->x1C = p->y;
    p->x32 = 0;
    p->x30 = 0;
    p->x02 = 0;
    p->x08 = 0;
    p->x54 = 0;
    p->x50 = 0;
    p->x0C &= ~1;
    p->x3C = ((struct Frame *)p->x88)[p->x02].x01;
    if ((s8)(((u8 *)p)[0x7F] << 3) < 0) {
        s16 x = (p->x >> 8) - ((struct Frame *)p->x88)[p->x02].x02;
        OAM(p)->x = x;
    } else {
        s16 x = (p->x >> 8) + ((struct Frame *)p->x88)[p->x02].x02;
        OAM(p)->x = x;
    }
    OAM(p)->y = (p->y >> 8) + ((struct Frame *)p->x88)[p->x02].x03;
}
