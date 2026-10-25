#include "player.h"

/* +0x7C: his OAM attributes 0 and 1 */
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

/* p->x88: his animation frames, 0x24 bytes each, indexed by p->x02 */
struct Frame {
    u8 x00;
    u8 x01;
    s8 x02;
    u8 x03;
    u8 pad[0x20];
};

#define OAM(p) ((struct OamBits *)&(p)->oam)

/* 0803CD7C: puts Mario's OAM x/y (+0x7C) from his position and the current frame's offsets */
void sub_0803CD7C(struct Player *p)
{
    if (p->x00 == 0 || p->x00 == 5 || p->x00 == 8) {
        if ((s8)(((u8 *)p)[0x7F] << 3) < 0)
            OAM(p)->x = (u16)(p->x >> 8) - ((struct Frame *)p->x88)[p->x02].x02;
        else
            OAM(p)->x = (u16)(p->x >> 8) + ((struct Frame *)p->x88)[p->x02].x02;
        OAM(p)->y = (p->y >> 8) + ((struct Frame *)p->x88)[p->x02].x03;
    }
}
