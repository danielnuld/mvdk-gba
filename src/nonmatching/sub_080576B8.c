/* NONMATCHING: one insn order: ROM emits movs r1,#0 (gPlayer->x99 = 0) between the x54 increment add and its strh; everything else matches */
#include "player.h"

struct Tbl {
    u8 x00;
    u8 x01;
    u8 pad_02[0x22];
};

extern u8 gUnk_030003C8;
extern u8 gUnk_030003C9;
extern s32 gUnk_030003E4;
extern s32 gUnk_030003F0;
extern s16 gUnk_030003DE;
extern s16 gUnk_030003E0;
extern struct Tbl gUnk_0854301C[];
extern struct Tbl gUnk_0851F440[];
extern struct Player *gUnk_030019AC;
extern u32 gUnk_03001A1C;
extern u8 gUnk_086604B8[];

u8 sub_08057E54(struct Player *o);
void sub_0805824C(struct Player *o);
void sub_08040FC0(s32 id, s32 x);
s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_08071E14(u32 a);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

void sub_080576B8(struct Player *o)
{
    s32 st = o->x04;
    s16 *t;
    s16 *u;
    u8 r;
    s32 *f0;
    s32 *e4;

    if (st == 1) {
        t = &o->x54;
        (*t)++;
        gPlayer->x99 = 0;
        r = sub_08057E54(o);
        u = t;
        if (r)
            return;
        if (gUnk_030003C8 == 0 && *u > 0xF9) {
            gUnk_030003C8 = 1;
            e4 = &gUnk_030003E4;
            *e4 = -0x1400;
            gUnk_030003DE = 0;
            f0 = &gUnk_030003F0;
            *f0 = sub_08071990(0x12, 0xC, 0x10, 0x40, 0, 0x80, 0);
            sub_08040FC0(*f0, *e4);
            return;
        }
        if (gUnk_030003E4 < gUnk_030019AC->x) {
            gUnk_030003E4 += 0x110;
            sub_08040FC0(gUnk_030003F0, gUnk_030003E4);
        } else if (gUnk_030003C8 == 1) {
            gUnk_030003C8 = 2;
            gUnk_030003DE = 0;
            gUnk_030003E0 = gUnk_0851F440[0].x01;
            sub_08071E14(0x12);
        }
        gUnk_030003E0--;
        if (gUnk_030003E0 <= 0) {
            gUnk_030003DE++;
            if (gUnk_030003C8 == 1) {
                if (gUnk_030003DE > 0x17)
                    gUnk_030003DE = 0;
                gUnk_030003E0 = gUnk_0854301C[gUnk_030003DE].x01;
            } else if (gUnk_030003C8 == 2) {
                if (gUnk_030003DE > 7)
                    gUnk_030003DE = 0;
                gUnk_030003E0 = gUnk_0851F440[gUnk_030003DE].x01;
            }
        }
        if (o->x0C & 1) {
            u16 save = *u;
            sub_0804A644(o, 2, o->x40, gUnk_030003C9, gUnk_086604B8);
            *u = save;
        }
    } else if (st == 2) {
        if ((o->x0C & 1) && o->x54 <= 0xF9) {
            o->x0C &= ~1;
            o->x02 = 0;
            sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        }
        if (gUnk_030003C8 == 0 && o->x54 > 0xF9) {
            gUnk_030003C8 = 1;
            e4 = &gUnk_030003E4;
            *e4 = -0x1400;
            gUnk_030003DE = 0;
            f0 = &gUnk_030003F0;
            *f0 = sub_08071990(0x12, 0xC, 0x10, 0x40, 0, 0x80, 0);
            sub_08040FC0(*f0, *e4);
        } else {
            if (gUnk_030003E4 < gUnk_030019AC->x) {
                gUnk_030003E4 += 0x110;
                sub_08040FC0(gUnk_030003F0, gUnk_030003E4);
            } else if (gUnk_030003C8 == 1) {
                gUnk_030003C8 = 2;
                gUnk_030003DE = 0;
                gUnk_030003E0 = gUnk_0851F440[0].x01;
                sub_08071E14(0x12);
            }
            gUnk_030003E0--;
            if (gUnk_030003E0 <= 0) {
                gUnk_030003DE++;
                if (gUnk_030003C8 == 1) {
                    if (gUnk_030003DE > 0x17)
                        gUnk_030003DE = 0;
                    gUnk_030003E0 = gUnk_0854301C[gUnk_030003DE].x01;
                } else if (gUnk_030003C8 == 2) {
                    if (gUnk_030003DE > 7)
                        gUnk_030003DE = 0;
                    gUnk_030003E0 = gUnk_0851F440[gUnk_030003DE].x01;
                }
            }
            if (gUnk_030003C8 == 2) {
                gUnk_03001A1C |= 0x2000;
                sub_0804A644(o, 3, o->x40, gUnk_030003C9, gUnk_086604B8);
                gPlayer->x99 = 1;
                gUnk_030003C8 = 0;
            }
        }
    } else {
        if (!sub_08057E54(o) && o->x54 > 0xA0)
            sub_0805824C(o);
    }
}
