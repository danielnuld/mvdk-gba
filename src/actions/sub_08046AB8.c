#include "player.h"

extern u16 gUnk_03001B70;
extern u32 gUnk_030009C0;
extern struct Player *gUnk_030019AC;
extern u16 gUnk_03000338;
extern u16 gUnk_0300033A;

#define CHECK(lo, hi)                                                                           \
    if (gUnk_030019AC->x + (lo) < p->x && p->x < gUnk_030019AC->x + (hi) && gUnk_03001B70 > 300) { \
        gUnk_03001B70 = 0;                                                                      \
        return 1;                                                                               \
    }

u8 sub_08046AB8(struct Player *p)
{
    gUnk_03001B70++;
    if (gUnk_030009C0 == 5 || gUnk_030009C0 == 2)
        gUnk_03001B70 = 0x12D;
    if (gUnk_030019AC->y - 0x1800 < p->y)
        return 0;
    if (gUnk_030019AC->y < p->y && p->y - gUnk_030019AC->y > 0x8000)
        return 0;
    if (gUnk_030019AC->x04 == 0x1C6 || gUnk_030019AC->x04 == 0x1CC || gUnk_030019AC->x04 == 0x1C0) {
        if (p->x40 == 1) {
            CHECK(-0x700, -0x400)
        } else {
            CHECK(-0x880, -0x780)
        }
    } else if (gUnk_030019AC->x04 == 0x1C7 || gUnk_030019AC->x04 == 0x1CD || gUnk_030019AC->x04 == 0x1C1) {
        if (p->x40 == 1) {
            gUnk_03000338 = gUnk_030019AC->x + 0x440;
            gUnk_0300033A = gUnk_030019AC->x + 0x800;
            CHECK(0x440, 0x800)
        } else {
            CHECK(0x80, 0x400)
        }
    } else if ((u16)(gUnk_030019AC->x04 - 0x1A0) <= 5) {
        if (p->x40 == 1) {
            CHECK(-0x400, 0)
        } else {
            CHECK(0x380, 0x480)
        }
    } else if (p->x40 == 1) {
        if (gUnk_030019AC->x43 > 0) {
            CHECK(-0xC80, -0xB80)
        } else {
            CHECK(-0x80, 0x80)
        }
    } else {
        if (gUnk_030019AC->x43 > 0) {
            CHECK(0xB80, 0xC80)
        } else {
            CHECK(-0x80, 0x80)
        }
    }
    return 0;
}
