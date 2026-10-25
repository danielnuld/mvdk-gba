#include "player.h"

struct ActionList {
    u8 pad_00[0x8];
    u32 x08;
    u32 x0C;
};

struct Frame {
    u8 x00;
    u8 x01;
    s8 x02;
    u8 x03;
    u8 pad[0x20];
};

#define LIST(o) ((struct ActionList *)(o)->x84)
#define FRAME(o) (&((struct Frame *)(o)->x88)[(o)->x02])
#define M gUnk_030019AC

extern u8 gUnk_03001A40;
extern u8 gUnk_030019F0;
extern struct Player *gUnk_030019AC;

s8 sub_0803F9A8(struct Player *p, s32 dx, s32 dy);
u8 sub_0804A264(struct Player *p, s32 dx);

void sub_0803FAFC(struct Player *p)
{
    if (gUnk_03001A40 != 0 && p->x3D == gUnk_030019F0) {
        if (LIST(M)->x0C & 0x1000000) {
            if (sub_0803F9A8(M, p->x30, p->x32)) {
                M->x36 += p->x30;
                M->y += p->x32;
                M->oam.y = (M->y >> 8) + FRAME(M)->x03;
                return;
            }
            gUnk_03001A40 = 0;
            gUnk_030019F0 = 0xFF;
            if (p->x3D == M->x43)
                M->x43 |= gUnk_030019F0;
        } else if (LIST(M)->x0C & 0x800000) {
            if ((u16)(M->x04 - 0x19) > 0xA) {
                gUnk_03001A40 = 0;
                gUnk_030019F0 = 0xFF;
                if (p->x3D == M->x43)
                    M->x43 |= gUnk_030019F0;
                return;
            }
            if (sub_0803F9A8(M, p->x30, p->x32)) {
                M->x36 += p->x30;
                M->y += p->x32;
                M->oam.y = (M->y >> 8) + FRAME(M)->x03;
                return;
            }
            gUnk_03001A40 = 0;
            gUnk_030019F0 = 0xFF;
        } else if (M->x0B != p->x3D) {
            if (M->x43 != p->x3D) {
                gUnk_03001A40 = 0;
                gUnk_030019F0 = 0xFF;
                if (p->x3D == M->x43)
                    M->x43 |= gUnk_030019F0;
                if (LIST(M)->x08 & 0x4000) {
                    if (p->x30 > 0 && M->x30 > 0)
                        sub_0804A264(M, 0x400);
                    else if (p->x30 < 0 && M->x30 < 0)
                        sub_0804A264(M, -0x400);
                }
            } else {
                if (sub_0803F9A8(M, p->x30, p->x32)) {
                        M->x36 += p->x30;
                    M->y += p->x32;
                    M->oam.y = (M->y >> 8) + FRAME(M)->x03;
                    return;
                }
                gUnk_03001A40 = 0;
                gUnk_030019F0 = 0xFF;
            }
        } else {
            if (sub_0803F9A8(M, p->x30, p->x32)) {
                M->x36 += p->x30;
                if (M->x43 == p->x3D)
                    return;
                M->y += p->x32;
                M->oam.y = (M->y >> 8) + FRAME(M)->x03;
                return;
            }
            gUnk_03001A40 = 0;
            gUnk_030019F0 = 0xFF;
            if (p->x3D == M->x43)
                M->x43 |= gUnk_030019F0;
        }
    } else {
        if (M->x32 < 0)
            return;
        if (LIST(M)->x0C & 2)
            return;
        if (M->x0B != p->x3D)
            return;
        if (M->y + ((s16 *)M->hitbox)[1] >= p->y + ((s16 *)p->hitbox)[1])
            return;
        if (sub_0803F9A8(M, p->x30, 0)) {
            M->x36 += p->x30;
            gUnk_03001A40 = 1;
            gUnk_030019F0 = p->x3D;
        }
        if (sub_0803F9A8(M, 0, p->x32)) {
            if (p->x00 == 0x97)
                M->y = (p->y & 0x8FFFFF00) - 0x1D00;
            else
                M->y += p->x32;
            M->oam.y = (M->y >> 8) + FRAME(M)->x03;
            gUnk_03001A40 = 1;
            gUnk_030019F0 = p->x3D;
        }
    }
}
