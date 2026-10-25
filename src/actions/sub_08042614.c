#include "player.h"

/* off-screen markers for the objects listed in gUnk_03001BB0 (sub_08042580 loads their graphics) */
struct Markers {
    s32 x[6];      /* +00 marker x on screen */
    s32 y[6];      /* +18 marker y */
    s32 cx[6];     /* +30 object x clamped */
    s32 cy[6];     /* +48 object y clamped */
    u8 pad_60;
    u8 dir[6];     /* +61 1 left, 2 right, 4 below, 8 above; 0 = on screen */
    u8 x67;
    u8 x68;
    u8 count;      /* +69 */
    u8 pad_6A[0x2];
    u32 x6C;
    u32 x70;
    u8 x74;        /* +74 some marker shown */
    u8 pad_75;
    u16 x76;       /* +76 sound timer (0x78 frames) */
    u16 x78;       /* +78 animation frame (0..5) */
    u16 x7A;       /* +7A frame timer */
    u32 x7C;       /* +7C graphics of the frame */
};

struct MarkerFrame {
    u8 tile;
    u8 duration;
    u8 pad[0x22];
};

extern struct Markers gUnk_03001AA0;
extern u8 gUnk_03001BC8;
extern u8 gUnk_03001B90;
extern struct Player *gUnk_03001BB0[];
extern s16 gUnk_03001724;
extern s16 gUnk_030012F4;
extern struct MarkerFrame gUnk_082E6868[];
extern u8 gUnk_082E6948[];

u8 sub_0804F1A4(void);
void sub_08071990(u32, u32, u32, u32, u32, u32, u32);

void sub_08042614(void)
{
    u8 i;
    u8 any;

    gUnk_03001AA0.count = gUnk_03001BC8;
    for (i = 0; i < gUnk_03001AA0.count; i++)
        gUnk_03001AA0.dir[i] = 0;
    if (gUnk_03001B90 != 0)
        return;

    for (i = 0; i < gUnk_03001AA0.count; i++) {
        struct Player *o = gUnk_03001BB0[i];
        s16 *h;
        s32 x, y, w, hgt, right, bottom;

        if (o->x04 == 0x28)
            continue;
        h = (s16 *)o->x64;
        w = (h[3] - h[2]) >> 8;
        hgt = (h[1] - h[0]) >> 8;
        y = ((o->y + h[0]) >> 8) - gUnk_030012F4;
        x = ((o->x + h[2]) >> 8) - gUnk_03001724;
        bottom = y + hgt;
        right = x + w;
        gUnk_03001AA0.x[i] = gUnk_03001AA0.cx[i] = x + 4;
        gUnk_03001AA0.y[i] = gUnk_03001AA0.cy[i] = y + 2;
        gUnk_03001AA0.x[i] -= 8;
        gUnk_03001AA0.y[i] -= 4;
        if (gUnk_03001AA0.cy[i] <= 7) {
            if (bottom < 0) {
                gUnk_03001AA0.dir[i] = 8;
                gUnk_03001AA0.y[i] = 0;
            } else {
                gUnk_03001AA0.y[i] = 4;
            }
            gUnk_03001AA0.cy[i] = 8;
        } else if (gUnk_03001AA0.cy[i] > 0x90) {
            if (y > 0xA0) {
                gUnk_03001AA0.dir[i] = 4;
                gUnk_03001AA0.y[i] = 0x98;
            } else {
                gUnk_03001AA0.y[i] = 0x8C;
            }
            gUnk_03001AA0.cy[i] = 0x90;
        }
        if (gUnk_03001AA0.cx[i] <= 7) {
            if (gUnk_03001AA0.dir[i] == 0 && right < 0) {
                gUnk_03001AA0.dir[i] = 1;
                gUnk_03001AA0.x[i] = 0;
            } else {
                gUnk_03001AA0.x[i] = 0;
            }
            gUnk_03001AA0.cx[i] = 8;
        } else if (gUnk_03001AA0.cx[i] > 0xE8) {
            if (gUnk_03001AA0.dir[i] == 0 && x > 0xF0) {
                gUnk_03001AA0.dir[i] = 2;
                gUnk_03001AA0.x[i] = 0xE8;
            } else {
                gUnk_03001AA0.x[i] = 0xE0;
            }
            gUnk_03001AA0.cx[i] = 0xE8;
        }
    }

    gUnk_03001AA0.x68++;
    if (gUnk_03001AA0.x68 > 0xB)
        gUnk_03001AA0.x68 = 0;
    gUnk_03001AA0.x67++;
    if (gUnk_03001AA0.x67 > 0x1F)
        gUnk_03001AA0.x67 = 0;
    any = 0;
    if (gUnk_03001AA0.x76 < 0x78)
        gUnk_03001AA0.x76++;
    for (i = 0; i < gUnk_03001AA0.count; i++) {
        if (gUnk_03001AA0.dir[i]) {
            any = 1;
            if (!gUnk_03001AA0.x74)
                gUnk_03001AA0.x74 = 1;
        }
    }
    if (!any) {
        gUnk_03001AA0.x78 = 0;
        gUnk_03001AA0.x7A = 0;
    } else if (gUnk_03001AA0.x7A == gUnk_082E6868[gUnk_03001AA0.x78].duration) {
        gUnk_03001AA0.x7A = 0;
        if (gUnk_03001AA0.x78 <= 4)
            gUnk_03001AA0.x78++;
        else
            gUnk_03001AA0.x78 = 0;
        gUnk_03001AA0.x7C = (u32)(gUnk_082E6948 + (gUnk_082E6868[gUnk_03001AA0.x78].tile << 10));
    } else {
        gUnk_03001AA0.x7A++;
    }
    if (!any && gUnk_03001AA0.x74)
        gUnk_03001AA0.x74 = 0;
    if (gUnk_03001AA0.x74) {
        if (sub_0804F1A4()) {
            gUnk_03001AA0.x74 = 0;
        } else if (gUnk_03001AA0.x76 == 0x78) {
            sub_08071990(0x58, 8, 0x10, 0x40, 0, 0x80, 0);
            gUnk_03001AA0.x76 = 0;
        }
    }
}
