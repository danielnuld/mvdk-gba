#include "player.h"

struct ActList {
    u8 pad_00[1];
    u8 x01;
    u8 pad_02[0xA];
    u32 xC;
};

struct Slot {
    void *list;
    s8 x04;
    u8 x05;
    u16 x06;
};

extern struct Player *gUnk_030019AC;
extern u8 gUnk_030003C9;
extern u8 gUnk_086604B8[];
extern u32 gUnk_03001968;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;
extern s32 gUnk_03000B6C;
extern u8 gUnk_03001C7C;
extern s16 gUnk_03001C44;
extern u16 gUnk_030003C0;
extern s8 gUnk_03000B80;
extern struct Slot *gUnk_030003C4;
extern s16 gUnk_030003DA;
extern s16 gUnk_030003DC;
extern struct Slot gUnk_08660310[];
extern struct Slot gUnk_08660118[];
extern struct Slot gUnk_08660380[];
extern struct Slot gUnk_08660188[];
extern struct Slot gUnk_08660420[];
extern struct Slot gUnk_08660228[];

void sub_0804A644(struct Player *p, s32 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_080583F4(u32 a);
void sub_08031A64(u32 a, s32 x, s32 y);
void sub_0804138C(u32 type, s32 dir, u16 x, u16 y);

u8 sub_08057E54(struct Player *o)
{
    struct Player *p;
    s32 b;

    if (((struct ActList *)gUnk_030019AC->x84)->xC & 0x1000000) {
        sub_0804A644(o, 0xA, 0, gUnk_030003C9, gUnk_086604B8);
        sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_03001968 = o->x00;
        if (!(gUnk_03001A1C & 0x40000))
            gUnk_03001A1C |= 0x10000;
        return 1;
    }
    if ((gUnk_03001A1C & 0x10000000) && o->x04 != 0xC && o->x04 != 0xD) {
        sub_0804A644(o, 0xC, 0, gUnk_030003C9, gUnk_086604B8);
        sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
    } else if (o->x4C >= 0) {
    p = &gPlayer[o->x4C];
    if (p->x00 == 0) {
        sub_080410B4(p->x3D, 0x10, 0);
        gUnk_03001A1C |= 0x10000000;
        if ((p->x >> 8) + (((struct ActList *)p->x84)->x01 >> 1)
                - ((o->x >> 8) + (((struct ActList *)o->x84)->x01 >> 1)) < 0) {
            sub_0804A644(o, 9, 1, gUnk_030003C9, gUnk_086604B8);
            sub_080583F4(0);
        } else {
            sub_0804A644(o, 9, 0, gUnk_030003C9, gUnk_086604B8);
            sub_080583F4(1);
        }
    } else if ((u16)(p->x00 - 0xE) <= 2) {
        if (((struct ActList *)p->x84)->xC & 0x800000) {
            b = (s8)--o->x34;
            if (b <= 0) {
                gUnk_03001C7C = 1;
                sub_0804A644(o, 0x10, 0, gUnk_030003C9, gUnk_086604B8);
                gUnk_030019A0 |= 0x20040000;
                gUnk_03000B6C += 0x1388;
                sub_08031A64(0x1388, (o->x >> 8) + 0x10, o->y >> 8);
            } else {
                if (b == 3) {
                    gUnk_03001C44 = b;
                    gUnk_030003C0 = 0xE;
                    if (gUnk_03000B80 == 1)
                        gUnk_030003C4 = gUnk_08660310;
                    else
                        gUnk_030003C4 = gUnk_08660118;
                    gUnk_030003DA = gUnk_030003DC = 0xE;
                } else if (b == 2) {
                    gUnk_03001C44 = 4;
                    gUnk_030003C0 = 0x14;
                    if (gUnk_03000B80 == 1)
                        gUnk_030003C4 = gUnk_08660380;
                    else
                        gUnk_030003C4 = gUnk_08660188;
                    gUnk_030003DA = gUnk_030003DC = 0x14;
                } else if (b == 1) {
                    gUnk_03001C44 = 5;
                    gUnk_030003C0 = 0x13;
                    if (gUnk_03000B80 == 1)
                        gUnk_030003C4 = gUnk_08660420;
                    else
                        gUnk_030003C4 = gUnk_08660228;
                    gUnk_030003DA = gUnk_030003DC = 0x13;
                }
                sub_0804A644(o, 0xE, o->x40, gUnk_030003C9, gUnk_086604B8);
            }
            sub_08071990(0x4A, 8, 0x10, 0x40, 0, 0x80, 0);
            o->x += 0x1000;
            o->y += -0x2000;
            gUnk_03001A1C |= 0x20000000;
            sub_0804138C(0xA, 0, (p->x >> 8) - 8, (p->y >> 8) + 0x10);
        } else if (gUnk_030019AC->x5C & 0x2000000) {
            sub_080410B4(gUnk_030019AC->x3D, 0x10, 0);
            if ((p->x >> 8) + (((struct ActList *)p->x84)->x01 >> 1)
                    - ((o->x >> 8) + (((struct ActList *)o->x84)->x01 >> 1)) < 0) {
                sub_0804A644(o, 9, 1, gUnk_030003C9, gUnk_086604B8);
                sub_080583F4(0);
            } else {
                sub_0804A644(o, 9, 0, gUnk_030003C9, gUnk_086604B8);
                sub_080583F4(1);
            }
        }
    }
    o->x4C = -1;
    o->x5C &= 0xFFFFFF00;
    return 1;
    }
    return 0;
}
