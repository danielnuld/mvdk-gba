#include "player.h"

extern struct Player *gUnk_030019AC;
extern u8 gUnk_030004E9;
extern u8 gUnk_086622A8[];
extern u32 gUnk_03001968;
extern u32 gUnk_03001A1C;
extern u16 gUnk_03000516;
extern u16 gUnk_03000514;
extern u32 gUnk_030019A0;
extern s32 gUnk_03000B6C;

void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_0805CA0C(s32);
void sub_08031A64(s32, s32, s32);
void sub_0804138C(u32 type, s32 dir, u16 x, u16 y);

u8 sub_0805C718(struct Player *o)
{
    struct Player *p;

    if (((u32 *)gUnk_030019AC->x84)[3] & 0x1000000) {
        sub_0804A644(o, 9, 0, gUnk_030004E9, gUnk_086622A8);
        sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_03001968 = o->x00;
        if (!(gUnk_03001A1C & 0x40000))
            gUnk_03001A1C |= 0x10000;
        return 1;
    }
    if ((gUnk_03001A1C & 0x10000000) && o->x04 != 0xB && o->x04 != 0xC) {
        gUnk_03000516 = 0;
        sub_0804A644(o, 0xB, 0, gUnk_030004E9, gUnk_086622A8);
        sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        return 0;
    }
    if (o->x4C >= 0) {
        p = &gPlayer[o->x4C];
        if (p->x00 == 0) {
            sub_080410B4(p->x3D, 0x10, 0);
            if ((p->x >> 8) + (((u8 *)p->x84)[1] >> 1) - ((o->x >> 8) + (((u8 *)o->x84)[1] >> 1)) < 0) {
                sub_0804A644(o, 5, 1, gUnk_030004E9, gUnk_086622A8);
                sub_0805CA0C(0);
            } else {
                sub_0804A644(o, 5, 0, gUnk_030004E9, gUnk_086622A8);
                sub_0805CA0C(1);
            }
        } else if (p->x00 == 0xB0) {
            if (((u32 *)p->x84)[3] & 0x800000) {
                o->x34--;
                gUnk_03000516 = 0;
                gUnk_03000514 -= 0x1E;
                if ((s8)o->x34 <= 0) {
                    gUnk_03001A1C |= 8;
                    sub_0804A644(o, 0xF, 0, gUnk_030004E9, gUnk_086622A8);
                    gUnk_030019A0 |= 0x20040000;
                    gUnk_03000B6C += 0x1388;
                    sub_08031A64(0x1388, (o->x >> 8) + 0x10, o->y >> 8);
                } else {
                    sub_0804A644(o, 0xD, o->x40, gUnk_030004E9, gUnk_086622A8);
                }
                sub_08071990(0x4A, 8, 0x10, 0x40, 0, 0x80, 0);
                o->x += 0x1000;
                o->y += -0x2000;
                gUnk_03001A1C |= 0x20000000;
                sub_0804138C(0xA, 0, (p->x >> 8) - 8, (p->y >> 8) + 0x10);
            } else if (gUnk_030019AC->x5C & 0x2000000) {
                sub_080410B4(gUnk_030019AC->x3D, 0x10, 0);
                if ((p->x >> 8) + (((u8 *)p->x84)[1] >> 1) - ((o->x >> 8) + (((u8 *)o->x84)[1] >> 1)) < 0) {
                    sub_0804A644(o, 5, 1, gUnk_030004E9, gUnk_086622A8);
                    sub_0805CA0C(0);
                } else {
                    sub_0804A644(o, 5, 0, gUnk_030004E9, gUnk_086622A8);
                    sub_0805CA0C(1);
                }
            }
        }
        o->x4C = -1;
        o->x5C &= 0xFFFFFF00;
        return 1;
    }
    return 0;
}
