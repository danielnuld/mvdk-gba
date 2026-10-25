#include "player.h"

struct Action {
    u8 pad00[0x4];
    s16 x04;
    u8 pad06[0x6];
    s16 x0C;
};

struct ActionList {
    u8 pad_00;
    u8 x01;
};

#define LIST(o) ((struct ActionList *)(o)->x84)

extern u32 gUnk_03001A1C;
extern struct Player *gUnk_030019AC;
extern struct { u8 pad[0x20]; u32 x20; } gUnk_03000B90;

s32 sub_0804F1DC(void);
s32 sub_0804F038(s32 x, s32 y, s16 w, s16 h);

static inline s8 near(s32 px, s32 py, s16 w, s16 h)
{
    s32 mx = (gUnk_030019AC->x >> 8) + (LIST(gUnk_030019AC)->x01 >> 1);
    s32 my = gUnk_030019AC->y >> 8;
    s32 speed = gUnk_030019AC->x30;

    if ((speed < 0 ? -speed : speed) > 0xFF)
        w <<= 1;
    if (my > py && my - py < h && (mx - px >= 0 ? mx - px : px - mx) < w)
        return 1;
    if (gUnk_03000B90.x20 & 1)
        return sub_0804F038(px, py, w, h);
    return 0;
}

s8 sub_0804795C(struct Player *p, struct Action *a)
{
    if (!(gUnk_03001A1C & 0x2000) || ((gUnk_03000B90.x20 & 1) && sub_0804F1DC()))
        return 0;
    return near((p->x >> 8) + (LIST(p)->x01 >> 1), p->y >> 8, a->x0C, a->x04);
}
