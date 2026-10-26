#include "player.h"

struct Res {
    u8 pad_00[0x11];
    u8 x11;
    u8 pad_12[0x19A];
    u8 x1AC;
    u8 x1AD;
};

extern struct Res *gUnk_030006E4;
extern u8 gUnk_086660E0[];

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0804A748(void *r, struct Player *p, s32 id, s32 flip, s32 pal, void *table);

#define SPAWN(id, f) \
    sub_0804A748((u8 *)gUnk_030006E4 + 0x18, o, id, (u8)o->x40, gUnk_030006E4->x11, gUnk_086660E0 + gUnk_030006E4->f * 0xAF0)

void sub_08068700(struct Player *o)
{
    if (o->x54 == 0x1E) {
        sub_08071990(0xAC, 8, 0x10, 0x40, 0, 0x80, 0);
        o->x5C = 0x400000;
        if (o->x00 == 0x87) {
            if (o->x04 == 0x16)
                SPAWN(0x17, x1AC);
            else
                SPAWN(0xA, x1AC);
        } else {
            if (o->x04 == 0x16)
                SPAWN(0x17, x1AD);
            else
                SPAWN(0xA, x1AD);
        }
    }
}
