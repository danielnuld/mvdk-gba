/* NONMATCHING: only registers/load order differ (gPlayer and 0xB0 constant swap r8/sb; gPlayer loaded after the mul in
 * the 2nd index). .greg: both GCSE pseudos (&gPlayer, 0xB0) have 3 refs; 0xB0 lives 80 vs 84, so it wins r8. The ROM
 * loads gPlayer before the mul at the 2nd index, which would end &gPlayer's life first; &gPlayer[i], gPlayer + i,
 * (u32)gPlayer + i * sizeof, an integer base local, and a static inline Slot(i) all keep the mul first. */
#include "player.h"

struct ActList {
    u8 pad_00[1];
    u8 x01;
    u8 pad_02[0xA];
    u32 xC;
};

extern struct Player *gUnk_030019AC;
extern u8 gUnk_0300068D;
extern u8 gUnk_086637A0[];
extern u32 gUnk_03001968;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern s32 gUnk_03000B6C;
extern s16 gUnk_03000684;
extern s8 *gUnk_03000688;
extern s16 gUnk_03000690;
extern s16 gUnk_03000692;
extern s8 gUnk_08663734[];
extern s8 gUnk_08663748[];
extern s8 gUnk_08663768[];

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_08061E5C(u32 a);
void sub_08031A64(u32 a, s32 x, s32 y);
void sub_0804138C(u32 type, s32 dir, u16 x, u16 y);
void sub_08039B64(u32 a);
u8 sub_08038DF4(u32, u32, u32, u32, u32, u32);
void sub_0804106C(void);

u8 sub_08061AD0(struct Player *o)
{
    struct Player *p;
    struct Player *q;
    s32 b;
    u32 x;
    u32 y;
    u8 i;

    if (((struct ActList *)gUnk_030019AC->x84)->xC & 0x1000000) {
        sub_0804A644(o, 9, 0, gUnk_0300068D, gUnk_086637A0);
        sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_03001968 = o->x00;
        if (!(gUnk_03001A1C & 0x40000))
            gUnk_03001A1C |= 0x10000;
        return 1;
    }
    if ((gUnk_03001A1C & 0x10000000) && o->x04 != 0xB && o->x04 != 0xC) {
        sub_0804A644(o, 0xB, 0, gUnk_0300068D, gUnk_086637A0);
        sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        return 0;
    }
    if (o->x4C > -1) {
        p = &gPlayer[o->x4C];
        if (p->x00 == 0) {
            sub_080410B4(p->x3D, 0x49, 0);
            if ((p->x >> 8) + (((struct ActList *)p->x84)->x01 >> 1)
                    - ((o->x >> 8) + (((struct ActList *)o->x84)->x01 >> 1)) < 0) {
                sub_0804A644(o, 6, 1, gUnk_0300068D, gUnk_086637A0);
                sub_08061E5C(0);
            } else {
                sub_0804A644(o, 6, 0, gUnk_0300068D, gUnk_086637A0);
                sub_08061E5C(1);
            }
        } else if (p->x00 == 0xC0) {
            if (gUnk_030019AC->x48 == o->x4C) {
                sub_080410B4(gUnk_030019AC->x3D, 0x49, 0);
                if ((p->x >> 8) + (((struct ActList *)p->x84)->x01 >> 1)
                        - ((o->x >> 8) + (((struct ActList *)o->x84)->x01 >> 1)) < 0) {
                    sub_0804A644(o, 6, 1, gUnk_0300068D, gUnk_086637A0);
                    sub_08061E5C(0);
                } else {
                    sub_0804A644(o, 6, 0, gUnk_0300068D, gUnk_086637A0);
                    sub_08061E5C(1);
                }
            } else if (((struct ActList *)p->x84)->xC & 0x800000) {
                x = p->x;
                y = p->y;
                sub_08039B64(p->x3D);
                i = sub_08038DF4(0xFF, 0xC1, 0, 0, 0, 0);
            q = (struct Player *)(i * sizeof(struct Player) + (u32)gPlayer);
                q->x = x - 0x800;
                q->y = y - 0x800;
                sub_0804106C();
            } else {
                o->x4C = -1;
                o->x5C &= 0xFFFFFF00;
                return 0;
            }
        } else if (p->x00 == 0xC1) {
            b = (s8)--o->x34;
            if (b <= 0) {
                sub_0804A644(o, 0xF, 0, gUnk_0300068D, gUnk_086637A0);
                gUnk_03001A1C |= 8;
                gUnk_030019A0 |= 0x20040000;
                gUnk_03000B6C += 0x1388;
                sub_08031A64(0x1388, (o->x >> 8) + 0x10, o->y >> 8);
            } else {
                if (b == 3) {
                    gUnk_03000684 = 5;
                    gUnk_03000688 = gUnk_08663734;
                    gUnk_03000690 = gUnk_03000692 = 0;
                } else if (b == 2) {
                    gUnk_03000684 = 8;
                    gUnk_03000688 = gUnk_08663748;
                    gUnk_03000690 = gUnk_03000692 = 0;
                } else if (b == 1) {
                    gUnk_03000684 = 0xE;
                    gUnk_03000688 = gUnk_08663768;
                    gUnk_03000690 = gUnk_03000692 = 0;
                }
                sub_0804A644(o, 0xD, o->x40, gUnk_0300068D, gUnk_086637A0);
            }
            sub_08071990(0x4A, 8, 0x10, 0x40, 0, 0x80, 0);
            o->x += 0x1000;
            o->y += -0x2000;
            gUnk_03001A1C |= 0x20000000;
            sub_0804138C(0xA, 0, (p->x >> 8) - 8, (p->y >> 8) + 0x10);
        } else {
            o->x4C = -1;
            o->x5C &= 0xFFFFFF00;
            return 0;
        }
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
        return 1;
    }
    return 0;
}
