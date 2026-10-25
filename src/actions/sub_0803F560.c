#include "player.h"

/* p->x88: animation frames, 0x24 bytes each, indexed by p->x02 */
struct Frame {
    u8 x00;
    u8 duration;
    s8 dx;
    u8 dy;
    u8 pad_04[4];
    u32 flags;  /* 4 = loop */
    u8 pad_0C[0x18];
};

/* p->x84: the current action list; +1 width, +2 height (px) */
struct ActList {
    u8 x00;
    u8 width;
    u8 height;
};

extern u32 gUnk_03001A1C;

void sub_0803F4B0(struct Player *a, struct Player *b);

#define FRAME(o) (((struct Frame *)(o)->x88)[(o)->x02])
#define LIST(o) ((struct ActList *)(o)->x84)

/* moves the object linked in p->x48 with p: centred on p, at a height that depends on its type */
void sub_0803F560(struct Player *p)
{
    struct Player *c = &gPlayer[p->x48];

    if ((s32)p->x48 <= 0)
        return;
    c->x28 = c->x;
    c->x2C = c->y;
    if (c->x5C & 0x40000) {
        sub_0803F4B0(p, c);
        return;
    }
    if (!(gUnk_03001A1C & 0x40)) {
        c->x = p->x + ((LIST(p)->width - LIST(c)->width) << 7);
        c->y = p->y;
        c->x02 = p->x02;
        c->oam.hFlip = p->oam.hFlip;
        if (p->oam.hFlip && c->x00 != 5)
            c->oam.x = (u16)(c->x >> 8) - FRAME(c).dx;
        else
            c->oam.x = (u16)(c->x >> 8) + FRAME(c).dx;
        c->oam.y = (c->y >> 8) + FRAME(c).dy;
        return;
    }
    if (--c->x3C == 0) {
        if (!(c->x5C & 0x40000000))
            c->x02++;
        if (c->x02 >= c->x03) {
            if (((struct Frame *)c->x88)->flags & 4)
                c->x02 = 0;
            else
                c->x02 = c->x03 - 1;
        }
        c->x3C = FRAME(c).duration;
    }
    c->x = p->x + ((LIST(p)->width - LIST(c)->width) << 7);
    if (p->oam.hFlip)
        c->oam.x = (u16)(c->x >> 8) - FRAME(c).dx;
    else
        c->oam.x = (u16)(c->x >> 8) + FRAME(c).dx;
    if (c->x00 == 5) {
        if (c->x04 == 0x20) {
            c->y = p->y;
            if (p->oam.hFlip)
                c->oam.x = (u16)(c->x >> 8) - FRAME(c).dx + 0x10;
            else
                c->oam.x = (u16)(c->x >> 8) + FRAME(c).dx + 0x10;
        } else if (c->x04 == 0x15 || c->x04 == 0x18) {
            c->x = p->x - 0x1000;
            c->y = p->y - 0x2000;
            if (p->oam.hFlip) {
                s16 x = (c->x >> 8) - FRAME(c).dx;
                c->oam.x = x;
            } else {
                s16 x = (c->x >> 8) + FRAME(c).dx;
                c->oam.x = x;
            }
        } else {
            c->y = p->y - (LIST(c)->height << 7) - 0x600;
        }
    } else if (c->x00 == 0x96 || c->x00 == 0xB0 || (u16)(c->x00 - 0xE) <= 2) {
        c->y = p->y - (LIST(c)->height << 7) - 0x600;
    } else if (c->x00 == 7 || c->x00 == 9) {
        c->y = p->y - (LIST(c)->height << 7) + 0x400;
    } else if (c->x00 == 0x64 || c->x00 == 0xBA) {
        c->y = p->y - (LIST(c)->height << 7) + 0x300;
    } else if (c->x00 == 0xBC || c->x00 == 0xC0) {
        c->y = p->y - (LIST(c)->height << 7) + 0x300;
    } else if ((u16)(c->x00 - 0x7D) <= 2) {
        c->y = p->y - (LIST(c)->height << 7) + 0x300;
    } else if (c->x00 == 0x6F) {
        c->y = p->y - (LIST(c)->height << 7) + 0x600;
    } else {
        if (c->x00 == 0x12 || c->x00 == 0x1D || c->x00 == 0x1E || c->x00 == 0x1F) {
            c->y = p->y - (LIST(c)->height << 7) + 0x200;
            c->oam.vFlip = 1;
        } else if (c->x00 == 0xC8) {
            c->y = p->y - (LIST(c)->height << 7) + 0x600;
        } else if (c->x00 == 8) {
            c->y = p->y - (LIST(c)->height << 7) - 0x500;
        } else if (c->x00 == 0xC1) {
            c->y = p->y - (LIST(c)->height << 7) + 0x600;
            c->oam.vFlip = 0;
        } else {
            c->y = p->y - (LIST(c)->height << 7) + 0x600;
        }
    }
    c->oam.y = (c->y >> 8) + FRAME(c).dy;
}
