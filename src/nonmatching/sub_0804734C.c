/* NONMATCHING: 6 diff lines left (fulldiff): the type == 0x72 tail. The ROM's 'return 1' there is a trampoline
 * 'bhi; b ret0; b ret1' into the copy after the 0x7D..0x7F/0xBA test (RTL: if (in range) goto ret0; goto ret1, the
 * far ret0 branch expanded by the backend); ours threads it to 'bhi ret1; b ret0', one 'b' short, so the B2 pool
 * after it is misaligned by 2. Tried all 256 goto ret1 / return 1 combinations of the 8 gotos: none better.
 * 'return 1' (not goto) in the 0x72 tail gives the ROM's long-jump form 'bhi; b ret0' + 'movs #1', but then jump2
 * cross-jumps the 0x75/0x7D copies into the 0x72 one instead of the reverse (10 lines; 256 combos tried again).
 * a->x06: 'p->x5C & (a->x06 % 16)' gives the ROM's 'ldrb; movs #0xf; ands r0, r1; ldr; ands r1, r0'. What matches:
 * o->x00 compared directly (an HImode value, gcse keeps it apart from the table index's zero_extend load, spilled as
 * a u16 at sp+0x14); the box call in the caller (an inlined call folds -0x700 into the arg move) and push() as an
 * inline returning s8 with a return in both branches (the lsls/asrs of 0); a block-scoped dx per type. */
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

static inline s8 push(struct Player *p, u32 hit, s32 d)
{
    if ((hit & 0x7F) == 0) {
        p->x += d;
        p->x5C &= ~0xF0;
        return 0;
    }
    return 0;
}

#define PUSH(p)                                                              \
    {                                                                        \
        s32 box[4];                                                          \
        if (p->x40 == 0) {                                                   \
            box[0] = p->boxLeft;                                             \
            box[2] = p->boxRight;                                            \
            box[1] = p->boxTop;                                              \
            box[3] = p->boxBottom;                                           \
            return push(p, sub_080066FC(box, -0x700, 0, 0), -0x400);         \
        } else {                                                             \
            box[0] = p->boxLeft;                                             \
            box[2] = p->boxRight;                                            \
            box[1] = p->boxTop;                                              \
            box[3] = p->boxBottom;                                           \
            return push(p, sub_080066FC(box, 0x700, 0, 0), 0x400);           \
        }                                                                    \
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
    s32 top, py;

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
    if (o->x00 == 0x6E || o->x00 == 0xC7 || o->x00 == 0xC6)
        goto ret1;
    if (o->x00 == 0x75 || o->x00 == 0x7B) {
        if (!(p->x5C & 1))
            return 0;
        return 1;
    }
    if ((o->x00 >= 0x7D && o->x00 <= 0x7F) || o->x00 == 0xBA) {
        if (!(p->x5C & 0xF))
            return 0;
    ret1:
        return 1;
    }
    if (o->x00 == 0x72) {
        if (p->x04 >= 0xF4 && p->x04 <= 0x11F)
            return 0;
        goto ret1;
    }
    if (!(p->x5C & (a->x06 % 16)))
        return 0;
    top = (o->y >> 8) + LIST(o)->x02;
    py = p->y >> 8;
    if (top - py - LIST(p)->x02 <= 9) {
        if (o->x00 == 0xB2)
            gUnk_03001D40 = 1;
        else if (o->x00 == 0xB4)
            gUnk_03001D3C = 1;
        else if (o->x00 == 0xB6)
            gUnk_03001D44 = 1;
        else if (gUnk_03000B90.x20 & 2)
            gUnk_03001B54 = 1;
        else
            goto ret1;
        return 0;
    }
    if (o->x00 == 0x69) {
        s32 dx;

        DX(p, o, dx);
        if (py == top - 0x20)
            goto ret1;
        if (dx <= 7)
            return 0;
        PUSH(p)
    }
    if (o->x00 == 0x6F) {
        s32 dx;

        DX(p, o, dx);
        if (py == top - 0x20)
            goto ret1;
        if (dx <= 0xB)
            return 0;
        if (gUnk_030019AC->x04 >= 0x1A0 && gUnk_030019AC->x04 <= 0x1CD)
            return 0;
        PUSH(p)
    }
    if (o->x00 == 0x64 || o->x00 == 0x6C || o->x00 == 0xC4 || o->x00 == 0x7D || o->x00 == 0x7E || o->x00 == 0x7F
        || o->x00 == 0xBC || o->x00 == 0xC0 || o->x00 == 0xBA) {
        s32 dx;

        DX(p, o, dx);
        if (p->y >> 8 == (o->y >> 8) + LIST(o)->x02 - 0x20)
            goto ret1;
        if (dx <= 7)
            return 0;
        PUSH(p)
    }
    if (o->x00 == 0xB2 || o->x00 == 0xB4 || o->x00 == 0xB6) {
        s32 dx;

        DX(p, o, dx);
        if (p->y >> 8 == (o->y >> 8) + LIST(o)->x02 - 0x20) {
            if (o->x00 == 0xB2)
                gUnk_03001D40 = 1;
            else if (o->x00 == 0xB4)
                gUnk_03001D3C = 1;
            else if (o->x00 == 0xB6)
                gUnk_03001D44 = 1;
            return 0;
        }
        if (dx <= 7)
            return 0;
        PUSH(p)
    }
    if (!(gUnk_03000B90.x20 & 2))
        goto ret1;
    {
    s32 dx;
    DX(p, o, dx);
    if (o->x00 == 0xC1) {
        gUnk_03001B54 = 1;
        return 0;
    }
    if (py == top - 0x20) {
        gUnk_03001B54 = 1;
        return 0;
    }
    if (dx <= 7)
        return 0;
    }
    return 0;
}
