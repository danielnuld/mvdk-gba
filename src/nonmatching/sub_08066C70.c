/* NONMATCHING: control flow and values right; register allocation (r4/r5/r6/r7 roles) and tail layout of the Y result differ */
#include "gameworld.h"

extern u8 gUnk_03001D54;
extern struct Player *gUnk_03001D50;
extern s16 gUnk_03001710;

static inline s32 rel(struct Player *t, s32 off)
{
    return t->y - (gUnk_03001710 * 0x80 + off);
}

u32 sub_08066C70(s16 *outX, s16 *outY)
{
    struct Player *t;
    struct Player *u;
    s32 x;
    s16 v;

    if (gUnk_03001D54) {
        t = gUnk_03001D50;
        if (t) {
            if (t->x04 == 0xB) {
                x = t->x;
                if (x >= -0x2000) {
                    if (x <= 0xEFFF) {
                        if ((u32)(t->y - gUnk_03001710 * 0x80 + 0x2000) > 0xBFFF) {
                            if (x < 0)
                                *outX = 0;
                            else if (x > 0xCFFF)
                                *outX = 0xD0;
                            else
                                *outX = x >> 8;
                            if (rel(gUnk_03001D50, 0) < -0x2000)
                                v = 8;
                            else
                                v = 0x70;
                            *outY = v;
                            return 1;
                        }
                    }
                }
            }
        } else {
            u = gUnk_030006E0->x0C;
            if (u) {
                x = u->x;
                if ((u32)(x + 0x3000) <= 0x10FFF) {
                    if ((u32)(u->y - gUnk_03001710 * 0x80 + 0x3000) > 0xBFFF) {
                        x = x + 0x1000;
                        if (x < 0)
                            *outX = 0;
                        else if (x > 0xCFFF)
                            *outX = 0xD0;
                        else
                            *outX = x >> 8;
                        if (rel(gUnk_030006E0->x0C, -0x1000) < -0x2000)
                            v = 8;
                        else
                            v = 0x70;
                        *outY = v;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
