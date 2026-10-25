/* NONMATCHING: 16 diff lines. (1) the shared "return 1" block: the ROM keeps the copy right after the 0x64 test
 * (every other return 1 branches back to it); ours keeps the one after p->x90 = 0 in the 0xC0 arm. (2) 0xBC: the ROM
 * cross-jumps the dx tail (movs 0x4000; b to the shared cmp/bgt of the 0x80 arm); ours keeps its own cmp. Everything else
 * (the duplicated abs tests, the 0x75/0x80 shared tails, the 0xC0 arms) matches. */
#include "player.h"

extern struct Player *gUnk_030019AC;
extern s8 gUnk_03000B58;
extern s8 gUnk_03000B80;

#define M gUnk_030019AC

u8 sub_08046854(struct Player *p)
{
    s32 d;

    if (p->x00 == 0x64) {
        if (p->x54 <= 0x77)
            return 0;
        if (p->y > M->y) {
            if (p->y - M->y > 0x1000)
                return 0;
        } else if (M->y - p->y > 0x1000)
            return 0;
        if (p->x40 == 1) {
            if (M->x - p->x > 0 && M->x - p->x < 0x1400)
                return 1;
        } else {
            if (p->x - M->x > 0x1000 && p->x - M->x < 0x2400)
                return 1;
        }
        return 0;
    } else if (p->x00 == 0x75) {
        if (p->y > M->y) {
            if (p->y - M->y > 0x1000)
                return 0;
        } else if (M->y - p->y > 0x1000)
            return 0;
        if (p->x40 == 0) {
            if (M->x40 != 0)
                return 0;
            if (M->x - p->x <= 0)
                return 0;
            if (M->x - p->x <= 0x3BFF)
                return 1;
        } else {
            if (M->x40 != 1)
                return 0;
            if (p->x - M->x <= 0x1000)
                return 0;
            if (p->x - M->x <= 0x4BFF)
                return 1;
        }
    } else if (p->x00 == 0xBC) {
        if (p->y > M->y) {
            if (p->y - M->y > 0x1000)
                return 0;
        } else if (M->y - p->y > 0x800)
            return 0;
        if ((p->x > M->x ? p->x - M->x : M->x - p->x) <= 0x4000)
            return 1;
    } else if (p->x00 == 0xC0) {
        if (gUnk_03000B58 == 4) {
            if (p->x90 > 0xB4) {
                p->x90 = 0;
                return 1;
            }
        } else if (gUnk_03000B80 == 1) {
            if (p->x90 > 0x12C || p->x <= 0x6FFF) {
                p->x90 = 0;
                return 1;
            }
        } else {
            if (p->x90 > 0x384 || p->x <= 0x6FFF) {
                p->x90 = 0;
                return 1;
            }
        }
    } else if (p->x00 == 0x78 || p->x00 == 0x81 || p->x00 == 0x82 || p->x00 == 0x83 || p->x00 == 0x84
               || p->x00 == 0x85 || p->x00 == 0x86) {
        if (p->y > M->y && p->y - M->y <= 0x1FFF)
            return 0;
        if (p->x >= M->x) {
            if (p->x - M->x <= 0x1FFF)
                return 1;
        } else if (M->x - p->x <= 0x1FFF)
            return 1;
    } else if (p->x00 == 0x80) {
        if (p->x40 == 0) {
            if (M->x40 != 1)
                return 0;
            if (M->x - p->x <= 0)
                return 0;
            if (M->x - p->x <= 0x3BFF)
                return 1;
        } else {
            if (M->x40 != 0)
                return 0;
            if (p->x - M->x <= 0x1000)
                return 0;
            if (p->x - M->x <= 0x4BFF)
                return 1;
        }
    }
    return 0;
}
