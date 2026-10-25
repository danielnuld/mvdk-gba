#include "player.h"
struct ActionList { u8 pad_00[0xC]; u32 x0C; };
extern struct Player *gUnk_030019AC;
static inline u8 BoxesOverlap(s32 l1, s32 r1, s32 t1, s32 b1, s32 l2, s32 r2, s32 t2, s32 b2)
{
    if (r1 > l2 && l1 < r2 && t1 < b2 && b1 > t2)
        return 1;
    return 0;
}
u8 sub_080478B0(struct Player *p, void *a)
{
    struct Player *o;

    if (p->x4C != -1) {
        o = &gPlayer[p->x4C];
        if (((struct ActionList *)o->x84)->x0C & 0x400000) {
            if (((struct ActionList *)gUnk_030019AC->x84)->x0C & 4) {
                struct Player *m = gUnk_030019AC;
                if (BoxesOverlap(m->boxLeft, m->boxRight, m->boxTop, m->boxBottom + 0x1000,
                                 o->boxLeft, o->boxRight, o->boxTop, o->boxBottom)) {
                    o->x5C &= ~0xF;
                    o->x4C = -1;
                    gUnk_030019AC->x5C &= ~0xF;
                    gUnk_030019AC->x4C = -1;
                    goto fail;
                }
            }
            return 1;
        }
    }
fail:
    return 0;
}
