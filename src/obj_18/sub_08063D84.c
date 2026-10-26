#include "obj18.h"

struct Frame {
    u8 x00;
    u8 x01;
    u8 pad_02[0x22];
};

extern u32 gUnk_03001A1C;
extern struct Frame gUnk_0851F440[];
extern struct Frame gUnk_0854301C[];

s32 sub_08033658(void);
u8 sub_08064574(struct Player *o);
void sub_08034238(void);
void sub_0803425C(u32 a, u32 b, u32 c);
void sub_08040FC0(s32 id, s32 x);
s32 sub_080410B4(s32 slot, u32 id, u32 vol);
void sub_08071E14(u32 a);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_08063D84(struct Player *o)
{
    u16 v;

    sub_08033658();
    if (o->x04 == 1) {
        o->x54++;
        gPlayer->x99 = 0;
        if (sub_08064574(o) == 0) {
            if (o->x54 == 0xBD) {
                sub_08034238();
                sub_0803425C(0, 0x20000, 0x3C);
            }
            if (gUnk_030006E0->x10 == 0 && o->x54 > 0xF9) {
                gUnk_030006E0->x10 = 1;
                gUnk_030006E0->x20 = -0x1400;
                gUnk_030006E0->x18 = 0;
                gUnk_030006E0->x60 = sub_080410B4(gUnk_030019AC->x3D, 0x12, 0xC);
                sub_08040FC0(gUnk_030006E0->x60, gUnk_030006E0->x20);
            } else {
                if (gUnk_030006E0->x20 < gUnk_030019AC->x) {
                    gUnk_030006E0->x20 += 0x110;
                    sub_08040FC0(gUnk_030006E0->x60, gUnk_030006E0->x20);
                } else if (gUnk_030006E0->x10 == 1) {
                    gUnk_030006E0->x10 = 2;
                    gUnk_030006E0->x18 = 0;
                    gUnk_030006E0->x1A = gUnk_0851F440[0].x01;
                    sub_08071E14(0x12);
                }
                gUnk_030006E0->x1A--;
                if ((s16)gUnk_030006E0->x1A <= 0) {
                    gUnk_030006E0->x18++;
                    if (gUnk_030006E0->x10 == 1) {
                        if ((s16)gUnk_030006E0->x18 > 0x17)
                            gUnk_030006E0->x18 = 0;
                        gUnk_030006E0->x1A = gUnk_0854301C[(s16)gUnk_030006E0->x18].x01;
                    } else if (gUnk_030006E0->x10 == 2) {
                        if ((s16)gUnk_030006E0->x18 > 7)
                            gUnk_030006E0->x18 = 0;
                        gUnk_030006E0->x1A = gUnk_0851F440[(s16)gUnk_030006E0->x18].x01;
                    }
                }
                if (o->x0C & 1) {
                    v = o->x54;
                    sub_0804A748(&gUnk_030006E0->act[0], o, 2, o->x40, gUnk_030006E0->x11, gUnk_086641E8);
                    o->x54 = v;
                }
            }
        }
    } else if (o->x04 == 2) {
        if ((o->x0C & 1) && o->x54 <= 0xF9) {
            o->x0C &= 0xFE;
            o->x02 = 0;
            sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        }
        if (o->x54 == 0xBD) {
            sub_08034238();
            sub_0803425C(0, 0x20000, 0x3C);
        }
        if (gUnk_030006E0->x10 == 0 && o->x54 > 0xF9) {
            gUnk_030006E0->x10 = 1;
            gUnk_030006E0->x20 = -0x1400;
            gUnk_030006E0->x18 = 0;
            gUnk_030006E0->x60 = sub_080410B4(gUnk_030019AC->x3D, 0x12, 0xC);
            sub_08040FC0(gUnk_030006E0->x60, gUnk_030006E0->x20);
        } else {
            if (gUnk_030006E0->x20 < gUnk_030019AC->x) {
                gUnk_030006E0->x20 += 0x110;
                sub_08040FC0(gUnk_030006E0->x60, gUnk_030006E0->x20);
            } else if (gUnk_030006E0->x10 == 1) {
                gUnk_030006E0->x10 = 2;
                gUnk_030006E0->x18 = 0;
                gUnk_030006E0->x1A = gUnk_0851F440[0].x01;
                sub_08071E14(0x12);
            }
            gUnk_030006E0->x1A--;
            if ((s16)gUnk_030006E0->x1A <= 0) {
                gUnk_030006E0->x18++;
                if (gUnk_030006E0->x10 == 1) {
                    if ((s16)gUnk_030006E0->x18 > 0x17)
                        gUnk_030006E0->x18 = 0;
                    gUnk_030006E0->x1A = gUnk_0854301C[(s16)gUnk_030006E0->x18].x01;
                } else if (gUnk_030006E0->x10 == 2) {
                    if ((s16)gUnk_030006E0->x18 > 7)
                        gUnk_030006E0->x18 = 0;
                    gUnk_030006E0->x1A = gUnk_0851F440[(s16)gUnk_030006E0->x18].x01;
                }
            }
            if (gUnk_030006E0->x10 == 2) {
                gUnk_03001A1C |= 0x2000;
                sub_0804A748(&gUnk_030006E0->act[0], o, 3, o->x40, gUnk_030006E0->x11, gUnk_086641E8);
                gPlayer->x99 = 1;
                gUnk_030006E0->x10 = 0;
            }
        }
    } else {
        if (sub_08064574(o) == 0 && gUnk_030006E0->x2C == 0) {
            gUnk_030006E0->x2C = gUnk_030006E0->x34;
            if (gUnk_030006E0->x30 != 0)
                sub_0804A748(&gUnk_030006E0->act[0], o, 9, 0, gUnk_030006E0->x11, gUnk_086641E8);
            else
                sub_0804A748(&gUnk_030006E0->act[0], o, 0xA, 1, gUnk_030006E0->x11, gUnk_086641E8);
        }
    }
}
