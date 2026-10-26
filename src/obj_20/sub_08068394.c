#include "player.h"

struct Res {
    u8 pad_00[0x11];
    u8 x11;
    u8 pad_12[0x19A];
    u8 x1AC;
};

extern u8 gUnk_03001B98;
extern struct Res *gUnk_030006E4;
extern u8 gUnk_086660E0[];

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0804A748(void *r, struct Player *p, s32 id, s32 flip, s32 pal, void *table);

#define SPAWN(id) \
    sub_0804A748((u8 *)gUnk_030006E4 + 0x18, o, id, (u8)o->x40, gUnk_030006E4->x11, gUnk_086660E0 + gUnk_030006E4->x1AC * 0xAF0)

void sub_08068394(struct Player *o)
{
    if (o->x00 == 0x87) {
        if (gUnk_03001B98) {
            SPAWN(7);
            return;
        }
        if (o->x54 == 0x58) {
            sub_08071990(0xB0, 8, 0x10, 0x40, 0, 0x80, 0);
        } else if (o->x54 == 0x68) {
            sub_080410B4(o->x3D, 0xEF, 0);
        } else if (o->x54 > 0x78) {
            sub_08071990(0xB5, 8, 0x10, 0x40, 0, 0x80, 0);
            SPAWN(1);
        }
    } else {
        if (gUnk_03001B98) {
            SPAWN(7);
            return;
        }
        if (o->x54 == 0x10C) {
            sub_08071990(0xB0, 8, 0x10, 0x40, 0, 0x80, 0);
        } else if (o->x54 > 0x12C) {
            sub_080410B4(o->x3D, 0xEF, 0);
            sub_08071990(0xB5, 8, 0x10, 0x40, 0, 0x80, 0);
            SPAWN(2);
        }
    }
}
