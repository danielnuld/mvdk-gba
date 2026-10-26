#include "global.h"

struct E {
    u8 x00, x01, x02, x03, x04, x05;
    u16 x06;
};
struct F {
    u8 pad[0x108];
    u8 *x108[1];
};
struct Obj {
    s32 x00;
    s32 x04;
    u16 x08;
    s16 x0A;
    u16 x0C;
    u16 x0E;
    u32 x10;
};
struct Cam {
    u8 pad_00[0xA];
    s16 x0A;
};

extern u8 gUnk_030002F4;
extern struct E *gUnk_030002FC;
extern struct F *gUnk_030002F0;
extern struct Obj *gUnk_03000300;
extern struct Obj *gUnk_03000304;
extern s16 gUnk_030002F8;
extern struct Cam gUnk_03001730;
extern s8 gUnk_03000B80;
extern s8 gUnk_03000B58;
extern const s16 gUnk_080A86D4[][2];

u32 sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_08040FC0(s32, s32);
void sub_08071E14(s32);

void sub_080372A0(void)
{
    struct E *e;
    struct Obj *o;
    u8 t;
    s32 i;

    switch (gUnk_030002F4) {
    case 0:
        e = gUnk_030002FC;
        if ((t = --e->x01) == 0) {
            if (e->x00 < e->x05 - 1) {
                e->x00++;
                e->x01 = gUnk_030002F0->x108[e->x00 + e->x04][0xB];
            } else {
                e->x06 = 1;
                gUnk_030002F4 = 1;
                gUnk_03000300->x10 = sub_08071990(0xEA, 0xC, 0x10, 0x40, t, 0x80, t);
                sub_08040FC0(gUnk_03000300->x10, gUnk_03000300->x00);
                sub_08071990(0xA8, 8, 0x10, 0x40, t, 0x80, t);
            }
        }
        break;
    case 1:
        e = &gUnk_030002FC[1];
        o = gUnk_03000300;
        if (o->x00 <= 0xEFFF) {
            o->x00 += o->x0A;
            sub_08040FC0(o->x10, o->x00);
        } else {
            gUnk_030002F4 = 2;
            sub_08071E14(0xEA);
            gUnk_03000304->x10 = sub_08071990(0x12, 0xC, 0x10, 0x40, 0, 0x80, 0);
            sub_08040FC0(gUnk_03000304->x10, gUnk_03000304->x00);
        }
        if (--e->x01 == 0) {
            if (e->x00 < e->x05 - 1) {
                if (e->x00 == 0 || e->x00 == 8 || e->x00 == 0x10)
                    sub_08071990(0xB1, 8, 0x10, 0x40, 0, 0x80, 0);
                e->x00++;
                e->x01 = gUnk_030002F0->x108[e->x00 + e->x04][0xB];
            } else {
                e->x06 = 1;
            }
        }
        break;
    case 2:
        o = gUnk_03000304;
        if (o->x00 <= 0x63FF) {
            o->x00 += o->x0A;
            sub_08040FC0(o->x10, o->x00);
        } else {
            o->x08 = 0x2D7;
            gUnk_030002F8 = -0x3200;
            gUnk_03001730.x0A = gUnk_030002F8 >> 8;
            gUnk_030002F4 = 3;
            sub_08071E14(0x12);
            if (gUnk_03000B80 == 0 || gUnk_03000B80 == 4)
                i = 0;
            else
                i = 1;
            sub_08071990(gUnk_080A86D4[gUnk_03000B58][i], 8, 0x10, 0x40, 0, 0x80, 0);
            *(volatile u16 *)0x04000000 |= 0x400;
        }
        break;
    case 3:
        gUnk_030002F8 += 0x80;
        if (gUnk_030002F8 >= 0) {
            gUnk_030002F8 = 0;
            gUnk_030002F4 = 4;
        }
        gUnk_03001730.x0A = gUnk_030002F8 >> 8;
        break;
    }
}
