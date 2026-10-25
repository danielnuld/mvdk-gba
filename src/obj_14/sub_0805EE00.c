#include "player.h"

struct ActList {
    u8 pad_00[1];
    u8 x01;
    u8 pad_02[0xA];
    u32 xC;
};

extern struct Player *gUnk_030019AC;
extern u8 gUnk_030005E9;
extern u8 gUnk_08662CA4[];
extern u32 gUnk_03001968;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern s32 gUnk_03000B6C;
extern u16 gUnk_030005E0;
extern void *gUnk_030005E4;
extern s16 gUnk_030005EA;
extern u16 gUnk_030005EC;
extern u8 gUnk_08662C44[];
extern u8 gUnk_08662C5C[];
extern u8 gUnk_08662C7C[];

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0805F2B4(u32 a);
void sub_08031A64(u32 a, s32 x, s32 y);
void sub_0804138C(u32 type, s32 dir, u16 x, u16 y);

u8 sub_0805EE00(struct Player *o)
{
    struct Player *p;
    s32 b;

    if (((struct ActList *)gUnk_030019AC->x84)->xC & 0x1000000) {
        sub_0804A644(o, 9, 0, gUnk_030005E9, gUnk_08662CA4);
        sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_03001968 = o->x00;
        if (!(gUnk_03001A1C & 0x40000))
            gUnk_03001A1C |= 0x10000;
        return 1;
    }
    if ((gUnk_03001A1C & 0x10000000) && o->x04 != 0xB && o->x04 != 0xC) {
        sub_0804A644(o, 0xB, 0, gUnk_030005E9, gUnk_08662CA4);
        sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
    } else if (o->x4C >= 0) {
        p = &gPlayer[o->x4C];
        if (p->x00 == 0) {
            sub_080410B4(p->x3D, 0x10, 0);
            gUnk_03001A1C |= 0x10000000;
            if ((p->x >> 8) + (((struct ActList *)p->x84)->x01 >> 1)
                    - ((o->x >> 8) + (((struct ActList *)o->x84)->x01 >> 1)) < 0) {
                sub_0804A644(o, 8, 1, gUnk_030005E9, gUnk_08662CA4);
                sub_0805F2B4(0);
            } else {
                sub_0804A644(o, 8, 0, gUnk_030005E9, gUnk_08662CA4);
                sub_0805F2B4(1);
            }
        } else if (p->x00 == 0xB2 || p->x00 == 0xB4 || p->x00 == 0xB6) {
            if (!(((struct ActList *)p->x84)->xC & 0x800000))
                return 0;
            b = (s8)--o->x34;
            if (b <= 0) {
                sub_0804A644(o, 0xF, 0, gUnk_030005E9, gUnk_08662CA4);
                gUnk_03001A1C |= 8;
                gUnk_030019A0 |= 0x20040000;
                gUnk_03000B6C += 0x1388;
                sub_08031A64(0x1388, (o->x >> 8) + 0x10, o->y >> 8);
            } else {
                if (b == 3) {
                    gUnk_030005E0 = 6;
                    gUnk_030005E4 = gUnk_08662C44;
                    gUnk_030005EA = gUnk_030005EC = 6;
                } else if (b == 2) {
                    gUnk_030005E0 = 8;
                    gUnk_030005E4 = gUnk_08662C5C;
                    gUnk_030005EA = gUnk_030005EC = 8;
                } else if (b == 1) {
                    gUnk_030005E0 = 10;
                    gUnk_030005E4 = gUnk_08662C7C;
                    gUnk_030005EA = gUnk_030005EC = 10;
                }
                sub_0804A644(o, 0xD, o->x40, gUnk_030005E9, gUnk_08662CA4);
            }
            sub_08071990(0x4A, 8, 0x10, 0x40, 0, 0x80, 0);
            o->x += 0x1000;
            o->y += -0x2000;
            gUnk_03001A1C |= 0x20000000;
            sub_0804138C(0xA, 0, (p->x >> 8) - 8, (p->y >> 8) + 0x10);
        }
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
        return 1;
    }
    return 0;
}
