#include "player.h"

extern s32 gUnk_03000324;
extern s32 gUnk_03000328;
extern struct Player *gUnk_030019AC;
extern const s16 gUnk_080B51F8[];
extern const s16 gUnk_080B51D8[];
extern s32 gUnk_03000314;
extern s32 gUnk_03000318;
extern s32 gUnk_0300031C;
extern s32 gUnk_03000320;
extern s16 gUnk_03001720;
extern s16 gUnk_0300170C;

#define X90(p) ((p)->x90)
#define X92(p) ((p)->x92)
/* the centre of an object's hitbox (x64 -> s16 top, bottom, left, right), 8.8 */
#define HB(o) ((s16 *)(o)->x64)
#define CENTER_X(o) ((o)->x + HB(o)[2] + ((HB(o)[3] - HB(o)[2]) >> 1))
#define CENTER_Y(o) ((o)->y + HB(o)[0] + ((HB(o)[1] - HB(o)[0]) >> 1))

void sub_0803A510(struct Player *p)
{
    s32 cx, cy, tx, ty;
    s32 dx, dy;
    s32 sx, sy;
    s32 a, b;
    u16 i;

    if (gUnk_03000324 == 0)
        gUnk_03000324 = p->x;
    if (gUnk_03000328 == 0)
        gUnk_03000328 = p->y;

    cx = CENTER_X(p);
    cy = CENTER_Y(p);
    tx = CENTER_X(gUnk_030019AC);
    ty = CENTER_Y(gUnk_030019AC);

    if (cx < tx) {
        dx = tx - cx;
        sx = 1;
    } else {
        dx = cx - tx;
        sx = -1;
    }
    if (cy < ty) {
        dy = ty - cy;
        sy = 1;
    } else {
        dy = cy - ty;
        sy = -1;
    }

    a = gUnk_080B51F8[0];
    b = gUnk_080B51F8[16];
    for (i = 0; i <= 14; i++) {
        if (dy < (gUnk_080B51D8[i + 1] * dx) >> 8) {
            a = gUnk_080B51F8[16 - i];
            b = gUnk_080B51F8[i];
            break;
        }
    }

    a *= sx;
    b *= sy;
    X90(p) += a;
    X92(p) += b;
    gUnk_03000314 += a;
    gUnk_03000318 += b;

    if (gUnk_03000314 > 128)
        gUnk_03000314 = 128;
    else if (gUnk_03000314 < -128)
        gUnk_03000314 = -128;
    if (gUnk_03000318 > 128)
        gUnk_03000318 = 128;
    else if (gUnk_03000318 < -128)
        gUnk_03000318 = -128;
    if (X90(p) > 128)
        X90(p) = 128;
    else if (X90(p) < -128)
        X90(p) = -128;
    if (X92(p) > 128)
        X92(p) = 128;
    else if (X92(p) < -128)
        X92(p) = -128;

    p->x30 += X90(p) >> 5;
    p->x32 += X92(p) >> 5;
    gUnk_0300031C += gUnk_03000314 >> 7;
    gUnk_03000320 += gUnk_03000318 >> 7;

    if (p->x30 > 128)
        p->x30 = 128;
    else if (p->x30 < -128)
        p->x30 = -128;
    if (p->x32 > 128)
        p->x32 = 128;
    else if (p->x32 < -128)
        p->x32 = -128;
    if (gUnk_0300031C > 256)
        gUnk_0300031C = 256;
    else if (gUnk_0300031C < -256)
        gUnk_0300031C = -256;
    if (gUnk_03000320 > 256)
        gUnk_03000320 = 256;
    else if (gUnk_03000320 < -256)
        gUnk_03000320 = -256;

    gUnk_03000324 += gUnk_0300031C;
    gUnk_03000328 += gUnk_03000320;

    if (p->x > (gUnk_03001720 - 16) << 8) {
        p->x = (gUnk_03001720 - 16) << 8;
        X90(p) = 0;
        p->x30 = 0;
        gUnk_03000314 = 0;
        gUnk_0300031C = 0;
    } else if (p->x < 0) {
        p->x = 0;
        X90(p) = 0;
        p->x30 = 0;
        gUnk_03000314 = 0;
        gUnk_0300031C = 0;
    }
    if (p->y > (gUnk_0300170C - 16) << 8) {
        p->y = (gUnk_0300170C - 16) << 8;
        X92(p) = 0;
        p->x32 = 0;
        gUnk_03000318 = 0;
        gUnk_03000320 = 0;
    } else if (p->y < -0x2000) {
        p->y = -0x2000;
        X92(p) = 0;
        p->x32 = 0;
        gUnk_03000318 = 0;
        gUnk_03000320 = 0;
    }
}
