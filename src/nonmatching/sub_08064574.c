/* NONMATCHING: r5/r6 swapped (the object pointer vs the zero flag) */
#include "obj18.h"

struct ActList {
    u8 pad_00[1];
    u8 x01;
    u8 pad_02[0xA];
    u32 xC;
};

extern struct Player *gUnk_030019AC;
extern u32 gUnk_03001968;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern u8 gUnk_03001A20;

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_080410B4(s32 slot, u32 id, u32 vol);
void sub_080647D4(s16 a);
void sub_08034238(void);
void sub_0803425C(u32 a, u32 b, u32 c);
u8 sub_0804138C(u8 type, s16 anim, u16 x, u16 y);

u32 sub_08064574(struct Player *o)
{
    struct Player *p;
    u32 f;

    f = ((struct ActList *)gUnk_030019AC->x84)->xC & 0x1000000;
    if (f) {
        sub_0804A748(&gUnk_030006E0->act[0], o, 0xB, 0, gUnk_030006E0->x11, gUnk_086641E8);
        sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_03001968 = o->x00;
        if (!(gUnk_03001A1C & 0x40000))
            gUnk_03001A1C |= 0x10000;
        return 1;
    }
    if (o->x4C >= 0) {
    p = &gPlayer[o->x4C];
    if (p->x00 == 0) {
        sub_080410B4(p->x3D, 0x49, 0);
        if ((p->x >> 8) + (((struct ActList *)p->x84)->x01 >> 1) - ((o->x >> 8) + (((struct ActList *)o->x84)->x01 >> 1)) < 0) {
            sub_0804A748(&gUnk_030006E0->act[0], o, 8, 1, gUnk_030006E0->x11, gUnk_086641E8);
            sub_080647D4(0);
        } else {
            sub_0804A748(&gUnk_030006E0->act[0], o, 8, 0, gUnk_030006E0->x11, gUnk_086641E8);
            sub_080647D4(1);
        }
    } else if (p->x00 == 0x1D || p->x00 == 0x1F || p->x00 == 0x1E) {
        if (gUnk_030019AC->x5C & 0x2000000) {
            sub_080410B4(gUnk_030019AC->x3D, 0x49, 0);
            if ((p->x >> 8) + (((struct ActList *)p->x84)->x01 >> 1) - ((o->x >> 8) + (((struct ActList *)o->x84)->x01 >> 1)) < 0) {
                sub_0804A748(&gUnk_030006E0->act[0], o, 8, 1, gUnk_030006E0->x11, gUnk_086641E8);
                sub_080647D4(0);
            } else {
                sub_0804A748(&gUnk_030006E0->act[0], o, 8, 0, gUnk_030006E0->x11, gUnk_086641E8);
                sub_080647D4(1);
            }
        }
    } else if (p->x00 == 0xC8) {
        if (((struct ActList *)p->x84)->xC & 0x800000) {
            gUnk_030006E0->x36 = 0;
            o->x34--;
            if ((s8)o->x34 == 1) {
                gUnk_030019A0 |= 0x20040000;
                gUnk_03001A20 = 6;
                sub_08034238();
                sub_0803425C(0, 0x20000, 0x1E);
            }
            sub_0804A748(&gUnk_030006E0->act[0], o, 0xD, 0, gUnk_030006E0->x11, gUnk_086641E8);
            gUnk_030006E0->act[0].x11 = 2;
            gUnk_030006E0->act[0].x12 = 0;
            o->y -= 0x40;
            sub_08071990(0x4A, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_0804138C(0xA, 0, (u16)((p->x >> 8) - 8), (u16)((p->y >> 8) + 0x10));
        }
    }
    o->x4C = -1;
    o->x5C &= ~0xFF;
    return 1;
    }
    return 0;
}
