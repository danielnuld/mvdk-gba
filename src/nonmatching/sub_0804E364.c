/* NONMATCHING: logic equivalent (incl. the floor probe's uninitialized ok); register allocation differs. With x
 * block-scoped next to o (was function scope) the diff drops from 160 to 119 lines. Left: ROM gives o r6 (first
 * branch) / r5 (second) and the four ok flags r5, r7, r6, r8, i.e. the ok flags are allocated before o and o reuses
 * the other branch's flag register; ours allocates o first (r5 in both), so the flags need r6..r9 (push of sb).
 * Declaration orders inside the blocks and the inline do not change it. */
#include "player.h"

struct AnimEntry;

struct Unk03000368 {
    s32 x;
    s32 y;
};

struct Box {
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

void sub_0804A644(struct Player *p, s16 anim, u8 flip, u8 palette, const struct AnimEntry *table);
u32 sub_080066FC(struct Box *, s32, s32, s32);
u8 sub_0804E9F4(struct Player *p, u8 right);
int abs(int);

extern struct Unk03000368 gUnk_03000368;
extern u8 gUnk_03001BC8;
extern struct Player *gUnk_03001BB0[];
extern u8 gUnk_03000386;
extern const struct AnimEntry gUnk_080B5F80[];

#define ABSDIFF(a, b) ((a) - (b) >= 0 ? (a) - (b) : (b) - (a))

static inline s32 absdiff(s32 a, s32 b)
{
    s32 d = a - b;
    if (d < 0)
        d = b - a;
    return d;
}

/* the floor probe 3 px to one side; never sets ok to 1 (the caller then reads an uninitialized value) */
static inline u8 sub_0804E364_floor(struct Player *p, u8 right)
{
    s32 dx = right ? 0x300 : -0x300;
    s16 *h = (s16 *)p->x64;
    struct Box box;
    u32 r;
    u8 ok;

    box.left = p->x + h[2] + dx;
    box.right = p->x + h[3] + dx;
    box.top = p->y + h[0];
    box.bottom = p->y + h[1];
    r = sub_080066FC(&box, 0, 0x100, 0) & 0x7F;
    if (r == 0)
        ok = 0;
    else if (r == 0xC)
        ok = 0;
    else if (r == 0xD)
        ok = 0;
    return ok;
}

u8 sub_0804E364(struct Player *p)
{
    if (gUnk_03000368.x - p->x > 0) {
        struct Player *o = gUnk_03001BB0[(s8)p->x0A + 1];
        s32 x;
        if ((s8)p->x0A < gUnk_03001BC8 - 1 && o->x04 != 0x28 && o->y == p->y) {
            if (ABSDIFF(o->x, p->x) > 0x2000)
                return 0;
            x = o->x - 0x600;
            if (abs(absdiff(p->x, x)) <= 0xFF) {
                if (p->x04 != 4)
                    p->x = x;
                return 0;
            }
            if (p->x > x) {
                if (sub_0804E9F4(p, 0))
                    return 0;
                if (!sub_0804E364_floor(p, 0))
                    return 0;
                sub_0804A644(p, 9, 0, gUnk_03000386, gUnk_080B5F80);
                p->x10 = o->x - 0x600;
                return 1;
            }
            if (p->x < x) {
                if (sub_0804E9F4(p, 1))
                    return 0;
                if (!sub_0804E364_floor(p, 1))
                    return 0;
                sub_0804A644(p, 9, 1, gUnk_03000386, gUnk_080B5F80);
                p->x10 = o->x - 0x600;
                return 1;
            }
        }
    } else {
        struct Player *o = gUnk_03001BB0[(s8)p->x0A + 1];
        s32 x;
        if ((s8)p->x0A < gUnk_03001BC8 - 1 && o->x04 != 0x28 && o->y == p->y) {
            if (ABSDIFF(o->x, p->x) > 0x2000)
                return 0;
            x = o->x + 0x600;
            if (abs(absdiff(p->x, x)) <= 0xFF) {
                if (p->x04 != 4)
                    p->x = x;
                return 0;
            }
            if (x > p->x) {
                if (sub_0804E9F4(p, 1))
                    return 0;
                if (!sub_0804E364_floor(p, 1))
                    return 0;
                sub_0804A644(p, 9, 1, gUnk_03000386, gUnk_080B5F80);
                p->x10 = o->x + 0x600;
                return 1;
            }
            if (x < p->x) {
                if (sub_0804E9F4(p, 0))
                    return 0;
                if (!sub_0804E364_floor(p, 0))
                    return 0;
                sub_0804A644(p, 9, 0, gUnk_03000386, gUnk_080B5F80);
                p->x10 = o->x + 0x600;
                return 1;
            }
        }
    }
    return 0;
}
