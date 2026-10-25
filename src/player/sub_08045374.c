#include "player.h"

u8 sub_08045374(struct Player *p, struct Player *o)
{
    s32 pl = p->boxLeft;
    s32 pr = p->boxRight;
    s32 pt = p->boxTop;
    s32 pb = p->boxBottom;
    s32 ol = o->boxLeft;
    s32 or = o->boxRight;
    s32 ot = o->boxTop;
    s32 ob = o->boxBottom;

    if (pb > ob + 0x1800)
        return 0;
    if (o->x00 == 0x6C) {
        if (p->x04 == 0x1C7) {
            if (pl < or && pr + 0x40 > ol && pr - 0x40 < ol && pt < ob && pb > ot) {
                p->x5C |= 0xF;
                o->x5C |= 0xF;
                p->x4C = o->x3D;
                o->x4C = p->x3D;
                return 1;
            }
        } else if (p->x04 == 0x1C6) {
            if (pr > ol && pl + 0x40 > or && pl - 0x40 < or && pt < ob && pb > ot) {
                p->x5C |= 0xF;
                o->x5C |= 0xF;
                p->x4C = o->x3D;
                o->x4C = p->x3D;
                return 1;
            }
        } else if (p->x40 == 0 && p->x04 != 0x1C7) {
            if (pr > ol && pl + 0x40 > or && pl - 0x40 < or && pt < ob && pb > ot) {
                p->x5C |= 0xF;
                o->x5C |= 0xF;
                p->x4C = o->x3D;
                o->x4C = p->x3D;
                return 1;
            }
        } else {
            if (pl < or && pr + 0x40 > ol && pr - 0x40 < ol && pt < ob && pb > ot) {
                p->x5C |= 0xF;
                o->x5C |= 0xF;
                p->x4C = o->x3D;
                o->x4C = p->x3D;
                return 1;
            }
        }
    } else {
        if (p->x04 == 0x1C7) {
            if (pl < or && pr + 0xC0 > ol && pr - 0xC0 < ol && pt < ob && pb > ot) {
                p->x5C |= 0xF;
                o->x5C |= 0xF;
                p->x4C = o->x3D;
                o->x4C = p->x3D;
                return 1;
            }
        } else if (p->x04 == 0x1C6) {
            if (pr > ol && pl + 0xC0 > or && pl - 0xC0 < or && pt < ob && pb > ot) {
                p->x5C |= 0xF;
                o->x5C |= 0xF;
                p->x4C = o->x3D;
                o->x4C = p->x3D;
                return 1;
            }
        } else if (p->x40 == 0) {
            if (pr > ol && pl + 0xC0 > or && pl - 0xC0 < or && pt < ob && pb > ot) {
                p->x5C |= 0xF;
                o->x5C |= 0xF;
                p->x4C = o->x3D;
                o->x4C = p->x3D;
                return 1;
            }
        } else {
            if (pl < or && pr + 0xC0 > ol && pr - 0xC0 < ol && pt < ob && pb > ot) {
                p->x5C |= 0xF;
                o->x5C |= 0xF;
                p->x4C = o->x3D;
                o->x4C = p->x3D;
                return 1;
            }
        }
    }
    return 0;
}
