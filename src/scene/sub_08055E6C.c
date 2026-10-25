#include "global.h"

struct Slot {
    u32 x00, x04;
    u16 x08, x0A, x0C, x0E;
    u8 x10, x11;
    u16 x12;
};

struct Pos {
    u8 pad[0x10];
    s32 x10, x14;
};

struct Ent {
    u8 pad[0xC];
    u16 x0C;
    u16 pad2;
    s32 x10, x14;
    u8 pad3[0x24];
    u32 x3C;
};

extern struct Slot *gUnk_03001C18;
extern struct Pos *gUnk_030019AC;
extern struct Pos *gUnk_03001998;
extern struct Pos *gUnk_03001960;

void sub_08055E6C(struct Ent *e)
{
    if (e->x3C & 8) {
        gUnk_03001C18[e->x0C].x00 = e->x10 + gUnk_030019AC->x10;
        gUnk_03001C18[e->x0C].x04 = e->x14 + gUnk_030019AC->x10;
    } else if (e->x3C & 0x20) {
        gUnk_03001C18[e->x0C].x00 = e->x10 + gUnk_03001998->x10;
        gUnk_03001C18[e->x0C].x04 = e->x14 + gUnk_03001998->x14 - 0x20;
    } else if (e->x3C & 0x10) {
        gUnk_03001C18[e->x0C].x00 = e->x10 + gUnk_03001960->x10;
        gUnk_03001C18[e->x0C].x04 = e->x14 + gUnk_03001960->x14;
    } else {
        if (e->x3C & 0x40) {
            gUnk_03001C18[e->x0C].x00 = e->x10;
        gUnk_03001C18[e->x0C].x04 = e->x14;
        } else {
        gUnk_03001C18[e->x0C].x00 = e->x10;
        gUnk_03001C18[e->x0C].x04 = e->x14;
        }
    }
    gUnk_03001C18[e->x0C].x12 = 0;
    gUnk_03001C18[e->x0C].x08 = 0;
    gUnk_03001C18[e->x0C].x0A = 0;
    gUnk_03001C18[e->x0C].x0C = 0;
    gUnk_03001C18[e->x0C].x0E = 0;
    gUnk_03001C18[e->x0C].x11 = 0;
    gUnk_03001C18[e->x0C].x10 = 0;
}
