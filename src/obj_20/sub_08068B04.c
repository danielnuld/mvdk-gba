#include "player.h"

struct Res {
    u8 pad_00[0x11];
    u8 x11;
    u8 pad_12[0xF6];
    s16 x108;
    s16 x10A;
    s16 x10C;
    s16 x10E;
    u8 pad_110[0x9C];
    u8 x1AC;
    u8 x1AD;
};

extern s16 gUnk_03001D64;
extern s16 gUnk_03001D68;
extern s16 gUnk_03001D58;
extern s16 gUnk_03001D5C;
extern struct Res *gUnk_030006E4;
extern u8 gUnk_086660E0[];

void sub_0804A748(void *r, struct Player *p, s32 id, s32 flip, s32 pal, void *table);

#define SPAWN(id, f) \
    sub_0804A748((u8 *)gUnk_030006E4 + 0x18, o, id, (u8)o->x40, gUnk_030006E4->x11, gUnk_086660E0 + gUnk_030006E4->f * 0xAF0)

void sub_08068B04(struct Player *o)
{
    if (o->x00 == 0x87) {
        if ((u32)(o->x - 0x27C0) <= 0x80 && o->y > 0x5FBF && o->y <= 0x5FBF + 0x81) {
            gUnk_03001D64 = (gUnk_030006E4->x108 * 256 - o->x) >> 5;
            gUnk_03001D68 = -((gUnk_030006E4->x10A * 256 - o->y) >> 5);
            SPAWN(0xE, x1AC);
        }
    } else {
        if ((u32)(o->x - 0xA7C0) <= 0x80 && o->y > 0x5FBF && o->y <= 0x5FBF + 0x81) {
            gUnk_03001D58 = -((gUnk_030006E4->x10C * 256 - o->x) >> 5);
            gUnk_03001D5C = -((gUnk_030006E4->x10E * 256 - o->y) >> 5);
            SPAWN(0xF, x1AD);
        }
    }
}
