#include "player.h"

struct Fail {
    u16 x00;
    u16 x02;
    u32 x04;
};

extern u8 gUnk_0300196C;
extern struct Player *gUnk_03001D38;
extern u8 gUnk_03000680[];
extern u8 gUnk_08663568[];
extern struct Fail gUnk_03001D20[];
extern u8 gUnk_03000548;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_08060010(struct Player *);
void sub_08061140(struct Player *);

#define ANIM(o) \
    if (o->x04 == 0) \
        sub_0804A644(o, 1, o->x40, gUnk_03000680[1], gUnk_08663568); \
    else if (o->x04 == 2) \
        sub_0804A644(o, 3, o->x40, gUnk_03000680[1], gUnk_08663568);

void sub_0805F5EC(struct Player *o)
{
    struct Player *p;
    s32 x;
    s32 px;

    if (gUnk_0300196C == 2) {
        p = gUnk_03001D38;
        if (p->y + 0x2000 > o->y + 0x800) {
            x = o->x + 0x800;
            px = p->x;
            if (x > px && x < px + 0x2000) {
                if (o->x40 == 1) {
                    ANIM(o)
                }
                o->x -= 0x80;
            } else {
                x = o->x + 0x800;
                px = gUnk_03001D38->x;
                if (x > px + 0x2000 && x < px + 0x4000) {
                    if (o->x40 == 0) {
                        ANIM(o)
                    }
                    o->x += 0x80;
                } else
                    goto L_fail;
            }
            sub_08061140(o);
            return;
        }
        if (o->y + 0x1400 > 0x9000) {
            o->y -= 0x80;
            sub_08061140(o);
            return;
        }
    L_fail:
        gUnk_03001D20[1].x02 = 0;
        gUnk_03001D20[1].x00 = 0;
        gUnk_03001D20[1].x04 = 3;
        gUnk_03000548 |= 2;
        goto L_far;
    }
    if (o->x > 0xC000) {
        if (o->x40 == 1) {
            ANIM(o)
        }
        o->x -= 0x80;
    } else {
        if (o->x > 0x1FFF)
            goto L_far;
        if (o->x40 == 0) {
            ANIM(o)
        }
        o->x += 0x80;
    }
    sub_08061140(o);
    return;
L_far:
    sub_08060010(o);
    sub_08061140(o);
}
