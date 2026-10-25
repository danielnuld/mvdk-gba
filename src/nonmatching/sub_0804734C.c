/* NONMATCHING: 626 diff lines (capstone, rom vs ours). What differs: (1) o->x00 (the type) is loaded once and
 * hoisted above the gUnk_030019AC-list test (PRE); the ROM loads it for the table index and again after the release
 * block, keeping it both in r6 and as a u16 spilled at sp+0x14; (2) register allocation follows (p in r7 and the action
 * in sb in the ROM); (3) block layout of the return-1 tail: the ROM keeps the copy right after the 0x7D..0x7F/0xBA
 * test and every other "return 1" jumps there (the goto below reproduces that). What matches: the push() inline with a
 * return in each branch gives the ROM's sign-extended 0 (lsls/asrs) after the box test; s8 return type. */
#include "player.h"

struct ActionList {
    u8 pad_00;
    u8 x01;
    u8 x02;
    u8 pad_03[9];
    u32 x0C;
};

struct Action {
    u8 pad_00[6];
    u8 x06;
};

struct Unk03000B90 {
    u8 pad_00[0x20];
    u32 x20;
};

#define LIST(o) ((struct ActionList *)(o)->x84)

extern s8 gUnk_030019A8;
extern struct Player *gUnk_030019AC;
extern const u8 gUnk_080B5328[];
extern struct Unk03000B90 gUnk_03000B90;
extern u8 gUnk_03001B54;
extern u8 gUnk_03001D3C;
extern u8 gUnk_03001D40;
extern u8 gUnk_03001D44;

u32 sub_080066FC(s32 *box, s32, u32, u32);

static inline u8 overlap(s32 l1, s32 r1, s32 t1, s32 b1, s32 l2, s32 r2, s32 t2, s32 b2)
{
    if (r1 > l2 && l1 < r2 && t1 < b2 && b1 > t2)
        return 1;
    return 0;
}

static inline s8 push(struct Player *p)
{
    s32 box[4];

    if (p->x40 == 0) {
        box[0] = p->boxLeft;
        box[2] = p->boxRight;
        box[1] = p->boxTop;
        box[3] = p->boxBottom;
        if ((sub_080066FC(box, -0x700, 0, 0) & 0x7F) == 0) {
            p->x += -0x400;
            p->x5C &= ~0xF0;
        }
        return 0;
    } else {
        box[0] = p->boxLeft;
        box[2] = p->boxRight;
        box[1] = p->boxTop;
        box[3] = p->boxBottom;
        if ((sub_080066FC(box, 0x700, 0, 0) & 0x7F) == 0) {
            p->x += 0x400;
            p->x5C &= ~0xF0;
        }
        return 0;
    }
}

#define DX(p, o, d)                                                                         \
    {                                                                                       \
        s32 t = (p->x >> 8) + (LIST(p)->x01 >> 1) - (o->x >> 8);                            \
        d = t - (LIST(o)->x01 >> 1);                                                        \
        if (d < 0)                                                                          \
            d = (LIST(o)->x01 >> 1) - t;                                                    \
    }

s8 sub_0804734C(struct Player *p, struct Action *a)
{
    struct Player *o;
    u16 type;
    s32 top, py, dx;

    if (gUnk_030019A8 != 0)
        goto ret1;
    if (p->x4C == -1)
        return 0;
    o = &gPlayer[p->x4C];
    if (!(LIST(o)->x0C & 0x200000))
        return 0;
    if ((LIST(gUnk_030019AC)->x0C & 4) && gUnk_080B5328[o->x00]
        && overlap(gUnk_030019AC->boxLeft, gUnk_030019AC->boxRight, gUnk_030019AC->boxTop,
                   gUnk_030019AC->boxBottom + 0x1000, o->boxLeft, o->boxRight, o->boxTop, o->boxBottom)) {
        o->x5C &= ~0xF;
        o->x4C = -1;
        gUnk_030019AC->x5C &= ~0xF;
        gUnk_030019AC->x4C = -1;
        return 0;
    }
    type = o->x00;
    if (type == 0x6E || type == 0xC7 || type == 0xC6)
        goto ret1;
    if (type == 0x75 || type == 0x7B) {
        if (!(p->x5C & 1))
            return 0;
        goto ret1;
    }
    if ((type >= 0x7D && type <= 0x7F) || type == 0xBA) {
        if (!(p->x5C & 0xF))
            return 0;
    ret1:
        return 1;
    }
    if (type == 0x72) {
        if (p->x04 >= 0xF4 && p->x04 <= 0x11F)
            return 0;
        goto ret1;
    }
    if (!(p->x5C & (a->x06 & 0xF)))
        return 0;
    top = (o->y >> 8) + LIST(o)->x02;
    py = p->y >> 8;
    if (top - py - LIST(p)->x02 <= 9) {
        if (type == 0xB2)
            gUnk_03001D40 = 1;
        else if (type == 0xB4)
            gUnk_03001D3C = 1;
        else if (type == 0xB6)
            gUnk_03001D44 = 1;
        else if (gUnk_03000B90.x20 & 2)
            gUnk_03001B54 = 1;
        else
            goto ret1;
        return 0;
    }
    if (type == 0x69) {
        DX(p, o, dx);
        if (py == top - 0x20)
            goto ret1;
        if (dx <= 7)
            return 0;
        return push(p);
    }
    if (type == 0x6F) {
        DX(p, o, dx);
        if (py == top - 0x20)
            goto ret1;
        if (dx <= 0xB)
            return 0;
        if (gUnk_030019AC->x04 >= 0x1A0 && gUnk_030019AC->x04 <= 0x1CD)
            return 0;
        return push(p);
    }
    if (type == 0x64 || type == 0x6C || type == 0xC4 || type == 0x7D || type == 0x7E || type == 0x7F
        || type == 0xBC || type == 0xC0 || type == 0xBA) {
        DX(p, o, dx);
        if (p->y >> 8 == (o->y >> 8) + LIST(o)->x02 - 0x20)
            goto ret1;
        if (dx <= 7)
            return 0;
        return push(p);
    }
    if (type == 0xB2 || type == 0xB4 || type == 0xB6) {
        DX(p, o, dx);
        if (p->y >> 8 == (o->y >> 8) + LIST(o)->x02 - 0x20) {
            if (type == 0xB2)
                gUnk_03001D40 = 1;
            else if (type == 0xB4)
                gUnk_03001D3C = 1;
            else if (type == 0xB6)
                gUnk_03001D44 = 1;
            return 0;
        }
        if (dx <= 7)
            return 0;
        return push(p);
    }
    if (!(gUnk_03000B90.x20 & 2))
        goto ret1;
    DX(p, o, dx);
    if (type == 0xC1)
        gUnk_03001B54 = 1;
    else if (py == top - 0x20)
        gUnk_03001B54 = 1;
    return 0;
}
