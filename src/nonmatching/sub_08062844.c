/* NONMATCHING: register allocation: ROM keeps o in r6, &gUnk_030006B8 in r8 and does not reuse the 0 from the sub_08062D8C result; logic is right */
#include "player.h"

struct Frame {
    u8 x00;
    u8 x01;
    u8 pad_02[0x22];
};

extern u8 gUnk_030006B8;
extern s32 gUnk_030006C8;
extern s32 gUnk_030006D8;
extern u16 gUnk_030006C0;
extern u16 gUnk_030006C2;
extern struct Frame gUnk_0851F440[];
extern struct Frame gUnk_0854301C[];
extern struct Player *gUnk_030019AC;
extern u32 gUnk_03001A1C;
extern u8 gUnk_030006B9;
extern u8 gUnk_08663C88[];
extern u8 gUnk_030019EC;
extern u16 gUnk_03001D4C;
extern u16 gUnk_030006DC;

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);
u32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
u8 sub_08062D8C(struct Player *);
void sub_08040FC0(s32 id, s32 x);
void sub_08071E14(u32);
void sub_08063A30(struct Player *);

void sub_08062844(struct Player *o)
{
    if (o->x04 == 1) {
        s16 *f = &o->x54;
        s16 *g;
        (*f)++;
        gPlayer->x99 = 0;
        if (sub_08062D8C(o))
            return;
        g = f;
        if (gUnk_030006B8 != 0 || *g < 0xFA) {
            if (gUnk_030006C8 < gUnk_030019AC->x) {
                gUnk_030006C8 += 0x110;
                sub_08040FC0(gUnk_030006D8, gUnk_030006C8);
            } else if (gUnk_030006B8 == 1) {
                gUnk_030006B8 = 2;
                gUnk_030006C0 = 0;
                gUnk_030006C2 = gUnk_0851F440[0].x01;
                sub_08071E14(0x12);
            }
            gUnk_030006C2--;
            if ((s16)gUnk_030006C2 <= 0) {
                gUnk_030006C0++;
                if (gUnk_030006B8 == 1) {
                    if ((s16)gUnk_030006C0 > 0x17)
                        gUnk_030006C0 = 0;
                    gUnk_030006C2 = gUnk_0854301C[(s16)gUnk_030006C0].x01;
                } else if (gUnk_030006B8 == 2) {
                    if ((s16)gUnk_030006C0 > 7)
                        gUnk_030006C0 = 0;
                    gUnk_030006C2 = gUnk_0851F440[(s16)gUnk_030006C0].x01;
                }
            }
            if (o->x0C & 1) {
                u16 t = *f;
                sub_0804A644(o, 2, o->x40, gUnk_030006B9, gUnk_08663C88);
                *f = t;
            }
            return;
        }
        gUnk_030006B8 = 1;
L29D6:
        gUnk_030006C8 = -0x1400;
        gUnk_030006C0 = 0;
        gUnk_030006D8 = sub_08071990(0x12, 0xC, 0x10, 0x40, 0, 0x80, 0);
        sub_08040FC0(gUnk_030006D8, gUnk_030006C8);
        return;
    }
    if (o->x04 == 2) {
        if ((o->x0C & 1) && o->x54 <= 0xF9) {
            o->x0C &= 0xFE;
            o->x02 = 0;
            sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        }
        if (gUnk_030006B8 == 0 && o->x54 > 0xF9) {
            gUnk_030006B8 = 1;
            goto L29D6;
        }
        if (gUnk_030006C8 < gUnk_030019AC->x) {
            gUnk_030006C8 += 0x110;
            sub_08040FC0(gUnk_030006D8, gUnk_030006C8);
        } else if (gUnk_030006B8 == 1) {
            gUnk_030006B8 = 2;
            gUnk_030006C0 = 0;
            gUnk_030006C2 = gUnk_0851F440[0].x01;
            sub_08071E14(0x12);
        }
        gUnk_030006C2--;
        if ((s16)gUnk_030006C2 <= 0) {
            gUnk_030006C0++;
            if (gUnk_030006B8 == 1) {
                if ((s16)gUnk_030006C0 > 0x17)
                    gUnk_030006C0 = 0;
                gUnk_030006C2 = gUnk_0854301C[(s16)gUnk_030006C0].x01;
            } else if (gUnk_030006B8 == 2) {
                if ((s16)gUnk_030006C0 > 7)
                    gUnk_030006C0 = 0;
                gUnk_030006C2 = gUnk_0851F440[(s16)gUnk_030006C0].x01;
            } else {
                return;
            }
        }
        if (gUnk_030006B8 != 2)
            return;
        gUnk_03001A1C |= 0x2000;
        sub_0804A644(o, 3, o->x40, gUnk_030006B9, gUnk_08663C88);
        gPlayer->x99 = 1;
        gUnk_030006B8 = 0;
        return;
    }
    if (sub_08062D8C(o))
        return;
    if (gUnk_030019EC == 0) {
        if (gUnk_03001D4C >= gUnk_030006DC) {
            gUnk_03001D4C = 0;
            sub_0804A644(o, 5, 0, gUnk_030006B9, gUnk_08663C88);
            return;
        }
    } else {
        if (gUnk_03001D4C >= gUnk_030006DC)
            goto call;
    }
    gUnk_03001D4C++;
call:
    sub_08063A30(o);
}