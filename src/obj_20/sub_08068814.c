#include "player.h"

struct Res {
    u8 pad_00[0x11];
    u8 x11;
    u8 pad_12[0x10A];
    s16 x11C;
    u8 pad_11E[0x8E];
    u8 x1AC;
    u8 x1AD;
};

extern u32 gUnk_03001938;
extern struct Res *gUnk_030006E4;
extern u8 gUnk_086660E0[];

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0806B2E8(void);
void sub_0804A748(void *r, struct Player *p, s32 id, s32 flip, s32 pal, void *table);

#define SPAWN(id, f) \
    sub_0804A748((u8 *)gUnk_030006E4 + 0x18, o, id, (u8)o->x40, gUnk_030006E4->x11, gUnk_086660E0 + gUnk_030006E4->f * 0xAF0)

void sub_08068814(struct Player *o)
{
    if (((o->x5C & 0xF0) >> 4) & 4) {
        if (o->x00 == 0x87) {
            if (o->x04 == 0x17) {
                sub_08071990(0xAE, 8, 0x10, 0x40, 0, 0x80, 0);
                SPAWN(0x10, x1AC);
            } else {
                SPAWN(0xB, x1AC);
            }
        } else {
            if (o->x04 == 0x17) {
                sub_08071990(0xAE, 8, 0x10, 0x40, 0, 0x80, 0);
                SPAWN(0x10, x1AD);
            } else {
                SPAWN(0xB, x1AD);
            }
        }
        if (!(gUnk_03001938 & 0x200)) {
            gUnk_03001938 |= 0x200;
            sub_0806B2E8();
            gUnk_030006E4->x11C = 0;
        }
        o->x5C = 0x500000;
    }
}
