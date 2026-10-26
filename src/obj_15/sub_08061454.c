#include "player.h"

struct Row {
    u8 x00;
    u8 x01;
    u8 pad_02[0x22];
};

extern u8 gUnk_0300068C;
extern u8 gUnk_0300068D;
extern s16 gUnk_03000694;
extern s16 gUnk_03000696;
extern s32 gUnk_0300069C;
extern u32 gUnk_030006A8;
extern struct Player *gUnk_030019AC;
extern u32 gUnk_03001A1C;
extern struct Row gUnk_0854301C[];
extern struct Row gUnk_0851F440[];
extern u8 gUnk_086637A0[];

u8 sub_08061AD0(struct Player *o);
void sub_08062574(struct Player *o);
void sub_08040FC0(u32 a, u32 b);
void sub_08071E14(u32 a);
u32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_08061454(struct Player *o)
{
    if (o->x04 == 1) {
        o->x54++;
        gPlayer->x99 = 0;
        if (sub_08061AD0(o) == 0) {
            if (gUnk_0300068C == 0 && o->x54 > 0xF9) {
                s32 *pos;
                u32 *dst;
                gUnk_0300068C = 1;
                pos = &gUnk_0300069C;
                *pos = -0x1400;
                gUnk_03000694 = 0;
                dst = &gUnk_030006A8;
                *dst = sub_08071990(0x12, 0xC, 0x10, 0x40, 0, 0x80, 0);
                sub_08040FC0(*dst, *pos);
                return;
            }
            if (gUnk_0300069C < gUnk_030019AC->x) {
                gUnk_0300069C += 0x110;
                sub_08040FC0(gUnk_030006A8, gUnk_0300069C);
            } else if (gUnk_0300068C == 1) {
                gUnk_0300068C = 2;
                gUnk_03000694 = 0;
                gUnk_03000696 = gUnk_0851F440[0].x01;
                sub_08071E14(0x12);
            }
            if (--gUnk_03000696 <= 0) {
                gUnk_03000694++;
                if (gUnk_0300068C == 1) {
                    if (gUnk_03000694 > 0x17)
                        gUnk_03000694 = 0;
                    gUnk_03000696 = gUnk_0854301C[gUnk_03000694].x01;
                } else if (gUnk_0300068C == 2) {
                    if (gUnk_03000694 > 7)
                        gUnk_03000694 = 0;
                    gUnk_03000696 = gUnk_0851F440[gUnk_03000694].x01;
                }
            }
            if (o->x0C & 1) {
                u16 save = o->x54;
                sub_0804A644(o, 2, o->x40, gUnk_0300068D, gUnk_086637A0);
                o->x54 = save;
            }
        }
    } else if (o->x04 == 2) {
        if ((o->x0C & 1) && o->x54 <= 0xF9) {
            o->x0C &= 0xFE;
            o->x02 = 0;
            sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        }
        if (gUnk_0300068C == 0 && o->x54 > 0xF9) {
            s32 *pos;
            u32 *dst;
            gUnk_0300068C = 1;
            pos = &gUnk_0300069C;
            *pos = -0x1400;
            gUnk_03000694 = 0;
            dst = &gUnk_030006A8;
            *dst = sub_08071990(0x12, 0xC, 0x10, 0x40, 0, 0x80, 0);
            sub_08040FC0(*dst, *pos);
            return;
        }
        if (gUnk_0300069C < gUnk_030019AC->x) {
            gUnk_0300069C += 0x110;
            sub_08040FC0(gUnk_030006A8, gUnk_0300069C);
        } else if (gUnk_0300068C == 1) {
            gUnk_0300068C = 2;
            gUnk_03000694 = 0;
            gUnk_03000696 = gUnk_0851F440[0].x01;
            sub_08071E14(0x12);
        }
        if (--gUnk_03000696 <= 0) {
            gUnk_03000694++;
            if (gUnk_0300068C == 1) {
                if (gUnk_03000694 > 0x17)
                    gUnk_03000694 = 0;
                gUnk_03000696 = gUnk_0854301C[gUnk_03000694].x01;
            } else if (gUnk_0300068C == 2) {
                if (gUnk_03000694 > 7)
                    gUnk_03000694 = 0;
                gUnk_03000696 = gUnk_0851F440[gUnk_03000694].x01;
            } else {
                return;
            }
        }
        if (gUnk_0300068C == 2) {
            gUnk_03001A1C |= 0x2000;
            sub_0804A644(o, 3, o->x40, gUnk_0300068D, gUnk_086637A0);
            gPlayer->x99 = 1;
            gUnk_0300068C = 0;
        }
    } else {
        if (sub_08061AD0(o) == 0 && o->x54 > 0xA0)
            sub_08062574(o);
    }
}
