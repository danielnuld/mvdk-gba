#include "player.h"

struct Res {
    u8 pad_00[0x11];
    u8 x11;
    u8 pad_12[0xF6];
    s16 x108;
    u8 pad_10A[2];
    s16 x10C;
    u8 pad_10E[0x9E];
    u8 x1AC;
};

extern struct Res *gUnk_030006E4;
extern u8 gUnk_086660E0[];

void sub_0804A748(void *r, struct Player *p, s32 id, s32 flip, s32 pal, void *table);

#define SPAWN(id) \
    sub_0804A748((u8 *)gUnk_030006E4 + 0x18, o, id, (u8)o->x40, gUnk_030006E4->x11, gUnk_086660E0 + gUnk_030006E4->x1AC * 0xAF0)

void sub_08068500(struct Player *o)
{
    if (o->x00 == 0x87) {
        if (o->x >= gUnk_030006E4->x108 * 256) {
            o->x = gUnk_030006E4->x108 * 256;
            SPAWN(6);
        }
    } else {
        if (o->x <= gUnk_030006E4->x10C * 256) {
            o->x = gUnk_030006E4->x10C * 256;
            SPAWN(6);
        }
    }
}
