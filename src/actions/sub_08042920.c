#include "player.h"

/* an animation frame (0x24 bytes): +0 tile block, +1 duration */
struct ArrowFrame {
    u8 tile;
    u8 duration;
    u8 pad[0x22];
};

/* the off-screen marker shown when the followed object leaves the screen */
struct OffscreenArrow {
    s32 x00;  /* screen x of ... (left - 4, clamped) */
    u8 pad_04[0x14];
    s32 x18;  /* top - 2 */
    u8 pad_1C[0x14];
    s32 x30;  /* left + 4 */
    u8 pad_34[0x14];
    s32 x48;  /* top + 2 */
    u8 pad_4C[0x15];
    u8 side;  /* +61: the side he left by (1 left, 2 right, 4 bottom, 8 top), 0 = on screen */
    u8 pad_62[5];
    u8 x67;   /* counts 0..31 */
    u8 x68;   /* counts 0..11 */
    u8 x69;
    u8 pad_6A[0xA];
    u8 x74;   /* set while off screen */
    u8 pad_75;
    u16 x76;  /* counts up to 0x78: the sound plays when it is reached */
    u16 frame;     /* +78 */
    u16 frameTime; /* +7A */
    u8 *tiles;     /* +7C: the current frame's graphics */
};

extern struct OffscreenArrow gUnk_03001AA0;
extern struct Player *gUnk_03001BD4;
extern u32 gUnk_03001A1C;
extern s16 gUnk_030012F4;
extern s16 gUnk_03001724;
extern struct ArrowFrame gUnk_082E6868[];
extern u8 gUnk_082E6948[];

u8 sub_0804F1A4(void);
void sub_08071990(s32, s32, s32, s32, s32, s32, s32);

void sub_08042920(void)
{
    struct Player *p;
    s16 *h;
    s32 w, hh, sx, sy, right, bottom;
    u32 f;
    u8 flag;

    gUnk_03001AA0.x69 = 1;
    gUnk_03001AA0.side = 0;
    p = gUnk_03001BD4;
    if (p->x04 <= 1)
        return;
    f = gUnk_03001A1C & 0x900;
    if (f)
        return;
    if (p->x04 == 0x33)
        return;
    h = (s16 *)p->x64;
    w = (h[3] - h[2]) >> 8;
    hh = (h[1] - h[0]) >> 8;
    sy = ((p->y + h[0]) >> 8) - gUnk_030012F4;
    sx = ((p->x + h[2]) >> 8) - gUnk_03001724;
    bottom = sy + hh;
    right = sx + w;
    gUnk_03001AA0.x30 = sx + 4;
    gUnk_03001AA0.x48 = sy + 2;
    gUnk_03001AA0.x00 = sx - 4;
    gUnk_03001AA0.x18 = sy - 2;
    if (gUnk_03001AA0.x48 <= 7) {
        if (bottom < 0) {
            gUnk_03001AA0.side = 8;
            gUnk_03001AA0.x18 = f;
        } else {
            gUnk_03001AA0.x18 = 4;
        }
        gUnk_03001AA0.x48 = 8;
    } else if (gUnk_03001AA0.x48 > 0x90) {
        if (sy > 0xA0) {
            gUnk_03001AA0.side = 4;
            gUnk_03001AA0.x18 = 0x98;
        } else {
            gUnk_03001AA0.x18 = 0x8C;
        }
        gUnk_03001AA0.x48 = 0x90;
    }
    if (gUnk_03001AA0.x30 <= 7) {
        if (gUnk_03001AA0.side == 0 && right < 0) {
            gUnk_03001AA0.side = 1;
            gUnk_03001AA0.x00 = 0;
        } else {
            gUnk_03001AA0.x00 = 0;
        }
        gUnk_03001AA0.x30 = 8;
    } else if (gUnk_03001AA0.x30 > 0xE8) {
        if (gUnk_03001AA0.side == 0 && sx > 0xF0) {
            gUnk_03001AA0.side = 2;
            gUnk_03001AA0.x00 = 0xE8;
        } else {
            gUnk_03001AA0.x00 = 0xE0;
        }
        gUnk_03001AA0.x30 = 0xE8;
    }
    gUnk_03001AA0.x68++;
    if (gUnk_03001AA0.x68 > 0xB)
        gUnk_03001AA0.x68 = 0;
    gUnk_03001AA0.x67++;
    if (gUnk_03001AA0.x67 > 0x1F)
        gUnk_03001AA0.x67 = 0;
    flag = 0;
    if (gUnk_03001AA0.x76 <= 0x77)
        gUnk_03001AA0.x76++;
    if (gUnk_03001AA0.side) {
        flag = 1;
        if (!gUnk_03001AA0.x74)
            gUnk_03001AA0.x74 = 1;
    }
    if (!flag) {
        gUnk_03001AA0.frame = 0;
        gUnk_03001AA0.frameTime = 0;
    } else if (gUnk_03001AA0.frameTime == gUnk_082E6868[gUnk_03001AA0.frame].duration) {
        gUnk_03001AA0.frameTime = 0;
        if (gUnk_03001AA0.frame <= 4)
            gUnk_03001AA0.frame++;
        else
            gUnk_03001AA0.frame = 0;
        gUnk_03001AA0.tiles = gUnk_082E6948 + (gUnk_082E6868[gUnk_03001AA0.frame].tile << 10);
    } else {
        gUnk_03001AA0.frameTime++;
    }
    if (!flag && gUnk_03001AA0.x74)
        gUnk_03001AA0.x74 = 0;
    if (gUnk_03001AA0.x74) {
        u8 r = sub_0804F1A4();

        if (r) {
            gUnk_03001AA0.x74 = 0;
        } else if (gUnk_03001AA0.x76 == 0x78) {
            sub_08071990(0x58, 8, 0x10, 0x40, r, 0x80, r);
            gUnk_03001AA0.x76 = r;
        }
    }
}
