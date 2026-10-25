#include "player.h"

/* the countdown shown next to gUnk_03001960 (frames in x10, digits in x28/x29) */
struct Countdown {
    s32 x00;  /* x of the left digit's box */
    s32 x04;  /* y */
    s32 x08;  /* x of the right side */
    s32 x0C;  /* y */
    s32 x10;  /* frames left */
    s8 x14;   /* seconds left (rounded up) */
    s8 x15;   /* 1 = running */
    u8 pad_16;
    u8 x17;   /* off-screen side: 1 left, 2 right, 4 below, 8 above */
    u8 x18;   /* visible (blink) */
    u8 pad_19[0xF];
    u8 x28;   /* ones */
    u8 x29;   /* tens */
    u8 x2A;   /* frame counter, 0..0x1F */
};

extern struct Countdown gUnk_03001A70;
extern u8 gUnk_03001A00;
extern u8 gUnk_080B521C[];
extern struct Player *gUnk_03001960;
extern s16 gUnk_030012F4;
extern s16 gUnk_03001724;
extern u8 gUnk_03001A38;
extern u16 gUnk_03001748;

void sub_08071990(u32, u32, u32, u32, u32, u32, u32);

/* per frame: blink (table 0x080B521C over the last 240 frames, with a tick sound), count down by gUnk_03001748
 * unless gUnk_03001A38, update the seconds digits (tick each second above 240 frames) and place the counter above
 * gUnk_03001960 clamped to the screen */
void sub_08041F70(void)
{
    struct Player *q;
    s16 *h;
    s32 w, hh, top, left, bottom, right, n;

    if (gUnk_03001A70.x15 != 1)
        return;
    if (!gUnk_03001A00) {
        gUnk_03001A70.x2A = 0xC;
        return;
    }
    if (gUnk_03001A70.x10 <= 0xD) {
        gUnk_03001A70.x18 = 0;
        gUnk_03001A70.x2A = 0xC;
    } else if (gUnk_03001A70.x10 <= 0xF0) {
        if (gUnk_080B521C[0xF0 - gUnk_03001A70.x10]) {
            gUnk_03001A70.x18 = 1;
            if (!gUnk_080B521C[0xEF - gUnk_03001A70.x10])
                sub_08071990(0x66, 8, 0x10, 0x40, 0, 0x80, 0);
        } else {
            gUnk_03001A70.x18 = 0;
            gUnk_03001A70.x2A = 0xC;
        }
    } else {
        gUnk_03001A70.x18 = 1;
    }
    q = gUnk_03001960;
    h = (s16 *)q->x64;
    w = (h[3] - h[2]) >> 8;
    hh = (h[1] - h[0]) >> 8;
    top = ((q->y + h[0]) >> 8) - gUnk_030012F4;
    left = ((q->x + h[2]) >> 8) - gUnk_03001724;
    bottom = hh + top;
    right = w + left;
    if (!gUnk_03001A38)
        gUnk_03001A70.x10 -= gUnk_03001748;
    if (gUnk_03001A70.x10 <= 0) {
        gUnk_03001A70.x15 = 0;
        gUnk_03001A70.x17 = 0;
        gUnk_03001A70.x18 = 0;
        return;
    }
    n = ((gUnk_03001A70.x10 * 0x444) >> 16) + 1;
    if (n != gUnk_03001A70.x14) {
        if (gUnk_03001A70.x10 > 0xF0)
            sub_08071990(0x66, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_03001A70.x14 = n;
        gUnk_03001A70.x29 = (gUnk_03001A70.x14 * 0x199A) >> 16;
        gUnk_03001A70.x28 = gUnk_03001A70.x14 - gUnk_03001A70.x29 * 10;
        if (gUnk_03001A70.x28 > 9) {
            gUnk_03001A70.x29++;
            gUnk_03001A70.x28 -= 10;
        }
    }
    gUnk_03001A70.x08 = left + 0x10;
    gUnk_03001A70.x0C = top - 8;
    gUnk_03001A70.x00 = left + 8;
    gUnk_03001A70.x04 = top - 8;
    gUnk_03001A70.x17 = 0;
    if (gUnk_03001A70.x04 <= 0xF) {
        if (bottom < 0) {
            gUnk_03001A70.x17 = 8;
            gUnk_03001A70.x04 = 0;
        } else {
            gUnk_03001A70.x04 = 0x10;
        }
        gUnk_03001A70.x0C = 0x10;
    } else if (gUnk_03001A70.x04 > 0x80) {
        if (top > 0xA0) {
            gUnk_03001A70.x17 = 4;
            gUnk_03001A70.x04 = 0x90;
        } else {
            gUnk_03001A70.x04 = 0x80;
        }
        gUnk_03001A70.x0C = 0x80;
    }
    if (gUnk_03001A70.x08 <= 0x17) {
        if (gUnk_03001A70.x17 == 0 && right < 0) {
            gUnk_03001A70.x17 = 1;
            gUnk_03001A70.x00 = 0;
        } else {
            gUnk_03001A70.x00 = 0x10;
        }
        gUnk_03001A70.x08 = 0x18;
    } else if (gUnk_03001A70.x08 > 0xD8) {
        if (gUnk_03001A70.x17 == 0 && left > 0xF0) {
            gUnk_03001A70.x17 = 2;
            gUnk_03001A70.x00 = 0xE0;
        } else {
            gUnk_03001A70.x00 = 0xD0;
        }
        gUnk_03001A70.x08 = 0xD8;
    }
    if (++gUnk_03001A70.x2A > 0x1F)
        gUnk_03001A70.x2A = 0;
}
