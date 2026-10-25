/* NONMATCHING: register allocation only: ROM keeps x in r4, y in r5 and copies w to r2 for the |dx| < w compares; this gives x r5, y r4 and compares with w in r3 (same instructions otherwise) */
#include "player.h"
struct A30Action { u8 pad_00[4]; s16 x04; u8 pad_06[6]; s16 x0C; };
struct A30List { u8 x00; u8 width; };
extern struct Player *gUnk_030019AC;
extern struct { u8 pad[0x20]; u32 x20; } gUnk_03000B90;
s32 sub_0804F0C4(s32 x, s32 y, s16 w, s16 h);
s8 sub_08047A30(struct Player *p, struct A30Action *a)
{
    s32 x = (p->x >> 8) + (((struct A30List *)p->x84)->width >> 1);
    s32 y = p->y >> 8;
    s32 w = a->x0C;
    s32 h = a->x04;
    s32 mx = (gUnk_030019AC->x >> 8) + (((struct A30List *)gUnk_030019AC->x84)->width >> 1);
    s32 my = gUnk_030019AC->y >> 8;
    s32 r;
    if (my <= y)
        return 0;
    if (my - y < h) {
        if ((mx - x >= 0 ? mx - x : x - mx) < w)
            return 0;
    }
    if (gUnk_03000B90.x20 & 1)
        r = sub_0804F0C4(x, y, w, h);
    else
        r = 1;
    return r;
}
