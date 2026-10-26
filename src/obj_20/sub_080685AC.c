#include "player.h"

struct Res {
    u8 pad_00[0x11];
    u8 x11;
    u8 pad_12[0x19A];
    u8 x1AC;
    u8 x1AD;
};

struct Pos {
    u8 pad_00[0x20];
    s32 x20;
    s32 x24;
};

extern struct Pos *gUnk_030019AC;
extern struct Res *gUnk_030006E4;
extern u8 gUnk_086660E0[];

void sub_0804A748(void *r, struct Player *p, s32 id, s32 flip, s32 pal, void *table);

#define SPAWN(id, f) \
    sub_0804A748((u8 *)gUnk_030006E4 + 0x18, o, id, (u8)o->x40, gUnk_030006E4->x11, gUnk_086660E0 + gUnk_030006E4->f * 0xAF0)

void sub_080685AC(struct Player *o)
{
    if (o->x54 <= 0x14)
        return;
    if (o->x54 == 0x28) {
        if (o->x00 == 0x87) {
            if (o->x04 == 0x15)
                SPAWN(0x16, x1AC);
            else
                SPAWN(9, x1AC);
        } else {
            if (o->x04 == 0x15)
                SPAWN(0x16, x1AD);
            else
                SPAWN(9, x1AD);
        }
    } else {
        if (o->x04 != 8)
            return;
        if (o->x > gUnk_030019AC->x20 + 0x800)
            return;
        if (o->x + 0x2000 < gUnk_030019AC->x20 + 0x800)
            return;
        if (o->y + 0x2000 >= gUnk_030019AC->x24)
            return;
        if (o->x00 == 0x87)
            SPAWN(9, x1AC);
        else
            SPAWN(9, x1AD);
    }
}
