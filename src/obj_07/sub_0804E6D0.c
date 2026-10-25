#include "player.h"

struct AnimEntry;

struct Unk03000368 {
    s32 x, d;
    s32 y;
};

void sub_0804A644(struct Player *p, s16 anim, u8 flip, u8 palette, const struct AnimEntry *table);
u8 sub_0804F2B4(struct Player *p, u8 right);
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

u8 sub_0804E6D0(struct Player *p)
{
    struct Player *o;
    s32 x;

    if (gUnk_03000368.x - p->x > 0) {
        o = gUnk_03001BB0[(s8)p->x0A + 1];
        if ((s8)p->x0A < gUnk_03001BC8 - 1 && o->x04 <= 0x35 && o->x04 != 0x28 && o->x43 == p->x43) {
            if (ABSDIFF(o->x, p->x) > 0x2000)
                return 0;
            x = o->x - 0x600;
            if (abs(absdiff(p->x, x)) <= 0xFF) {
                p->x = x;
                return 0;
            }
            if (p->x > x) {
                if (sub_0804F2B4(p, 0))
                    return 0;
                sub_0804A644(p, 0x38, 0, gUnk_03000386, gUnk_080B5F80);
                p->x10 = o->x - 0x600;
                return 1;
            }
            if (p->x < x) {
                if (sub_0804F2B4(p, 1))
                    return 0;
                sub_0804A644(p, 0x38, 1, gUnk_03000386, gUnk_080B5F80);
                p->x10 = o->x - 0x600;
                return 1;
            }
        }
    } else {
        o = gUnk_03001BB0[(s8)p->x0A + 1];
        if ((s8)p->x0A < gUnk_03001BC8 - 1 && o->x04 <= 0x35 && o->x04 != 0x28 && o->x43 == p->x43) {
            if (ABSDIFF(o->x, p->x) > 0x2000)
                return 0;
            x = o->x + 0x600;
            if (abs(absdiff(p->x, x)) <= 0xFF) {
                p->x = x;
                return 0;
            }
            if (x > p->x) {
                if (sub_0804F2B4(p, 1))
                    return 0;
                sub_0804A644(p, 0x38, 1, gUnk_03000386, gUnk_080B5F80);
                p->x10 = o->x + 0x600;
                return 1;
            }
            if (x < p->x) {
                if (sub_0804F2B4(p, 0))
                    return 0;
                sub_0804A644(p, 0x38, 0, gUnk_03000386, gUnk_080B5F80);
                p->x10 = o->x + 0x600;
                return 1;
            }
        }
    }
    return 0;
}
