#include "player.h"

/* p->x88: animation frames, 0x24 bytes each, indexed by p->x02 */
struct Frame {
    u8 x00;
    u8 x01;
    s8 x02;
    u8 x03;
    u8 pad[0x20];
};

/* copies a's position, frame and horizontal flip to b, then puts b's OAM x/y from them (as sub_0803CD7C) */
void sub_0803F4B0(struct Player *a, struct Player *b)
{
    u32 flip;

    b->x = a->x;
    b->y = a->y;
    b->x02 = a->x02;
    flip = a->oam.hFlip;
    b->oam.hFlip = flip;
    if (flip)
        b->oam.x = (u16)(b->x >> 8) - ((struct Frame *)b->x88)[b->x02].x02;
    else
        b->oam.x = (u16)(b->x >> 8) + ((struct Frame *)b->x88)[b->x02].x02;
    b->oam.y = (b->y >> 8) + ((struct Frame *)b->x88)[b->x02].x03;
}
