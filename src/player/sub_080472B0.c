#include "player.h"

struct ActionList {
    u8 pad00[0xC];
    u32 x0C;
};

extern u32 gUnk_030019A0;
extern struct Player *gUnk_030019AC;

u8 sub_0804A218(struct Player *p, s32 left, s32 right, s32 top, s32 bottom);

u8 sub_080472B0(struct Player *p)
{
    struct Player *o;

    if (gUnk_030019A0 & 0x10000)
        return 1;
    if (p->x4C != -1) {
        o = &gPlayer[p->x4C];
        if (((struct ActionList *)o->x84)->x0C & 0x100000) {
            if (((struct ActionList *)gUnk_030019AC->x84)->x0C & 4) {
                if (sub_0804A218(o, gUnk_030019AC->boxLeft, gUnk_030019AC->boxRight, gUnk_030019AC->boxTop,
                                 gUnk_030019AC->boxBottom + 0x1000)) {
                    o->x5C &= ~0xF;
                    o->x4C = -1;
                    gUnk_030019AC->x5C &= ~0xF;
                    gUnk_030019AC->x4C = -1;
                    return 0;
                }
            }
            return 1;
        }
    }
    return 0;
}
