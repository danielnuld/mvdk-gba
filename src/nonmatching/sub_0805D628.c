/* NONMATCHING: same as sub_0805CFE4: dead-chain const/load order, tail ldrh/zero-extension of the flip value. */
#include "player.h"

struct ActList {
    u8 pad_00[0xC];
    u32 xC;
};

struct AnimReq {
    u8 x00;
    u8 x01;
    u16 x02;
    u8 pad_04[0x18];
    u32 x1C;
    u8 pad_20[0x8];
};

extern s16 gUnk_030012E4;
extern u32 gUnk_03001A1C;
extern s32 gUnk_03000B6C;
extern u8 gUnk_03001978;
extern u8 gUnk_030019A8;
extern u8 gUnk_03000510;
extern u16 gUnk_03000512;
extern u8 gUnk_03000540;
extern u8 gUnk_03000541;
extern u8 gUnk_08662778[];
extern u8 gUnk_08662A00[];
extern struct Player *gUnk_030019AC;

void *memset(void *, int, u32);
void sub_08039B64(u8 slot);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_08031A64(u32 a, s32 x, s32 y);
void sub_0803ED98(struct Player *, struct AnimReq *, u32);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);
u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);

void sub_0805D628(struct Player *o)
{
    struct AnimReq r;
    struct AnimReq *rp;
    s32 x;
    s32 f;
    struct Player **pp = &gPlayer;
    u8 id = o->x3D;
    struct Player *pl = *pp;

    if (o->x54 > 0xC7 || (o->y >> 8) >= gUnk_030012E4) {
        sub_08039B64(id);
        return;
    }
    if (o->x4C == 0) {
        if (gUnk_030019AC->x5C & 0x2000000) {
            gUnk_03001978 = 1;
            sub_08039B64(o->x3D);
        } else {
            u16 t = gUnk_030019AC->x04;
            if (!((((u16)(t - 0xF4) > 0x2B && (s16)t != 0x19 && (s16)t != 0x1A
                     && (u16)(t - 0x19A) > 3)
                    || gUnk_030019AC->boxTop < o->boxTop)
                   && (u16)(gUnk_030019AC->x04 - 0x1B) > 7)) {
                sub_080410B4(o->x3D, 0x75, 0);
                if (o->x04 == 4) {
                    x = o->x;
                    if (x <= 0xFFF)
                        f = 1;
                    else if (x <= 0x3FFF)
                        f = 0;
                    else if (x <= 0x6FFF)
                        f = 1;
                    else if (x > 0x9FFF) {
                        f = 1;
                        if (x > 0xD000)
                            f = 0;
                    } else
                        f = 0;
                    gUnk_03000510 = 1;
                    sub_08038DF4(0xFF, 0xCA, 0, (x >> 8) + 8, (o->y >> 8) + 8, 0);
                    gUnk_03000510 = 0;
                    sub_08039B64(o->x3D);
                    return;
                }
                if (o->x04 == 6) {
                    x = o->x;
                    if (x <= 0xFFF)
                        f = 1;
                    else if (x <= 0x3FFF)
                        f = 0;
                    else if (x <= 0x6FFF)
                        f = 1;
                    else if (x > 0x9FFF) {
                        f = 1;
                        if (x > 0xD000)
                            f = 0;
                    } else
                        f = 0;
                    sub_0804A644(o, 7, f, gUnk_03000540, gUnk_08662A00);
                    o->x5C = 0;
                    o->x4C = -1;
                    return;
                }
                sub_08031A64(gPlayer[o->x3D].xAC, (o->x >> 8) + 8, (o->y >> 8) - 8);
                gUnk_03000B6C += gPlayer[o->x3D].xAC;
                if ((s8)gUnk_030019AC->x40 == 0)
                    sub_0804A644(o, 8, 0, gUnk_03000541, gUnk_08662A00);
                else
                    sub_0804A644(o, 8, 1, gUnk_03000541, gUnk_08662A00);
                o->x5C = 0x100000;
                return;
            }
            sub_080410B4(gUnk_030019AC->x3D, 0x10, 0);
            gUnk_03001A1C |= 0x10000000;
            gUnk_030019AC->x34--;
            if ((s8)gUnk_030019AC->x34 <= 0) {
                if (((struct ActList *)gUnk_030019AC->x84)->xC & 0x4000)
                    gUnk_030019A8 = 1;
                else
                    gUnk_03001978 = 3;
            } else {
                gUnk_03001978 = 2;
            }
            sub_08039B64(o->x3D);
            return;
        }
    } else if (gUnk_030019AC->x5C & 0x2000000) {
        o->x4C = -1;
    } else if (o->x4C >= 0) {
        if (pl[o->x4C].x00 == 0xB0) {
            rp = &r;
            memset(rp, 0, sizeof(*rp));
            rp->x02 = 7;
            sub_0804A644(o, 8, 1, gUnk_03000541, gUnk_08662A00);
            sub_080410B4(o->x3D, 0xF4, 0);
            o->x5C = 0x100000;
            sub_0803ED98(&gPlayer[o->x4C], rp, 7);
            gPlayer[o->x4C].x5C &= 0xFFFFF3FF;
            gPlayer[o->x4C].x60 &= 0xBFF0FFFF;
        }
    }
    if ((o->x5C & 0xF0) >> 4 & 4) {
        u16 t = o->x04;
        if (o->y > 0x77FF && t == 6) {
            sub_080410B4(o->x3D, 0xB8, 0);
            sub_08038DF4(0xFF, 0xB0, 0, (o->x >> 8) + 8, (o->y >> 8) + 8, 0);
            sub_08039B64(o->x3D);
        } else {
            x = o->x;
            if (x <= 0xFFF)
                f = 1;
            else if (x > 0xD000)
                f = 0;
            else if (o->x04 == 4 || o->x04 == 6) {
                f = 0;
                if (x < gUnk_030019AC->x)
                    f = 1;
            } else {
                f = gUnk_08662778[gUnk_03000512++];
                if (gUnk_03000512 == 0x10)
                    gUnk_03000512 = 0;
            }
            if (o->x04 == 4) {
                sub_0804A644(o, 4, f, gUnk_03000540, gUnk_08662A00);
                sub_080410B4(o->x3D, 0xF3, 0);
            } else if (o->x04 == 6) {
                sub_0804A644(o, 6, f, gUnk_03000540, gUnk_08662A00);
                sub_080410B4(o->x3D, 0xF3, 0);
            } else {
                sub_0804A644(o, 5, f, gUnk_03000541, gUnk_08662A00);
                sub_080410B4(o->x3D, 0xF4, 0);
            }
            o->x5C = 0x100000;
        }
    }
    if (o->x08 == 0x18)
        o->x5C = 0;
}
