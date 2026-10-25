#include "player.h"

struct AnimFrameHdr {
    u8 pad[8];
    u32 x08;
};

/* one animation of an object type (0x18 bytes) */
struct ObjAnim {
    struct AnimFrameHdr *x00;
    u32 x04;
    struct OamData *x08;
    u32 x0C;
    u8 pad10[8];
};

/* an object type's description (sub_08038D1C) */
struct ObjDesc {
    struct ObjAnim *x00;
    u8 x04;
    u8 x05;
    u8 x06;
    u8 x07;
    u16 x08;
    u16 x0A;
    u16 x0C;
    u8 pad0E[6];
    s16 x14[4];
    s16 x1C;
    s16 x1E;
    u32 x20;
};

/* the object's OAM attributes at +0x7C (x7C, x80 in struct Player) */
struct PlayerOam {
    u8 pad[0x7C];
    struct OamData oam;
};
#define OAM(o) (((struct PlayerOam *)(o))->oam)

struct Unk03000B90 {
    u8 pad[0x20];
    u32 x20;
};

extern s32 gUnk_030009C0;
extern s16 gUnk_03001724;
extern struct Unk03000B90 gUnk_03000B90;
extern u32 gUnk_03001A1C;
extern struct Player *gUnk_03001998;
extern u8 gUnk_03001980;
extern struct Player *gUnk_03001960;
extern struct Player *gUnk_03001964;
extern s8 gUnk_03000B80;
extern u8 gUnk_03001BA0;
extern u32 gUnk_03001D54;

struct ObjDesc *sub_08038D1C(u8 type);
u8 sub_08038DF4(u8 a, u8 b, s32 c, u16 x, u16 y, u32 f);
void sub_080382EC(struct Player *, u32, u32, u32);
void sub_0803DD20(struct Player *, struct ObjAnim *, u32);
void sub_08038C4C(void);
void sub_0804EF38(void);
void sub_0804EF98(struct Player *);
void sub_0804ADB8(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_0804FCBC(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_08069F0C(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_0805744C(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_0805949C(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_0805BA60(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_0805E360(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_08061200(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_080625F0(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_08063B20(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_0806A22C(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_08065240(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_080654AC(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_08065730(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_080662AC(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_08066444(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_080665DC(struct Player *, struct Player *, u8, u8, struct ObjDesc *);
void sub_08066904(struct Player *, struct Player *, u8, u8, struct ObjDesc *);

/* the height in 8-pixel tiles of object slot's hitbox, 0 for no slot */
static inline s32 HitboxTiles(u8 slot)
{
    struct Player *o = &gPlayer[slot];
    s16 *hb;

    if (slot > 0x13)
        return 0;
    hb = (s16 *)o->x64;
    return (((hb[1] - hb[0]) >> 8) + 7) >> 3;
}

/* spawns an object of type in slot (> 0x13: the first free one), anim (-1: the type's default) at x, y (pixels);
 * returns its slot, 0xFF when none */
u8 sub_080394A8(u8 slot, u8 type, u16 anim, u16 x, u16 y)
{
    struct ObjDesc *d;
    u8 i;
    struct Player *obj;
    struct Player *o;
    struct ObjAnim *a;

    d = sub_08038D1C(type);
    if (d == NULL)
        return 0xFF;
    if (slot > 0x13) {
        if (gUnk_030009C0 == 0xD || gUnk_030009C0 == 5 || gUnk_030009C0 == 2) {
            i = type;
            if (i != 0) {
                for (i = 1; i < 20; i++) {
                    if (gPlayer[i].x98 == 0)
                        break;
                }
            }
        } else {
            for (i = 0; i < 20; i++) {
                if (gPlayer[i].x98 == 0)
                    break;
            }
        }
    } else {
        i = slot;
    }
    if (i > 0x13)
        return 0xFF;

    if ((s16)anim == -1) {
        if (type == 0) {
            if (gUnk_030009C0 == 2) {
                if (x > gUnk_03001724 + 0x73)
                    anim = 0xE0;
                else
                    anim = 0xE1;
            } else if (gUnk_030009C0 == 5) {
                if (x > gUnk_03001724 + 0x73)
                    anim = 0xE0;
                else
                    anim = 0xE1;
            } else if (gUnk_03000B90.x20 & 8) {
                if (x > gUnk_03001724 + 0x73)
                    anim = 1;
                else
                    anim = 2;
            } else {
                if (gUnk_03001A1C & 0x8000000)
                    anim = 0xE1;
                else
                    anim = 0xE0;
            }
        } else if (type == 2) {
            anim = (gUnk_03000B90.x20 >> 3) & 1;
        } else {
            anim = d->x08;
        }
    } else if (d->x0A <= (s16)anim) {
        return 0xFF;
    }

    obj = &gPlayer[i];
    obj->x98 = 1;
    obj->x99 = 1;
    obj->x9A = 0;
    obj->xAC = d->x20;
    a = &d->x00[(s16)anim];
    o = obj;
    o->x3D = i;
    o->x64 = (u32)d->x14;
    o->x44 = d->x0C;
    o->x = (x << 8) - d->x1C;
    o->y = (y << 8) - d->x1E + (HitboxTiles(o->x3D) << 11);
    o->x10 = o->x28 = o->x;
    o->x14 = o->x2C = o->y;
    o->x5C = 0;
    o->x60 = 0;
    o->x02 = 0;
    o->x08 = 0;
    o->x0C = 0;
    if ((gUnk_03000B90.x20 & 8) && gUnk_030009C0 != 2)
        sub_080382EC(obj, 0x55, 0, 0);

    if (type == 7) {
        sub_0804ADB8(obj, o, 7, i, d);
    } else if (type == 9) {
        o->x0C |= 0x80;
        sub_0804FCBC(obj, o, 9, i, d);
    } else if (type == 0x27) {
        sub_08069F0C(obj, o, 0x27, i, d);
        o->x0C |= 0x80;
    } else if (type == 0xB) {
        o->x0C |= 0x80;
        sub_0805744C(obj, o, 0xB, i, d);
    } else if (type == 0xC) {
        o->x0C |= 0x80;
        sub_0805949C(obj, o, 0xC, i, d);
    } else if (type == 0xD) {
        o->x0C |= 0x80;
        sub_0805BA60(obj, o, 0xD, i, d);
    } else if (type == 0x14) {
        o->x0C |= 0x80;
        sub_0805E360(obj, o, 0x14, i, d);
    } else if (type == 0x15) {
        o->x0C |= 0x80;
        sub_08061200(obj, o, 0x15, i, d);
    } else if (type == 0x16) {
        o->x0C |= 0x80;
        sub_080625F0(obj, o, 0x16, i, d);
    } else if (type == 0x18) {
        sub_08063B20(obj, o, 0x18, i, d);
    } else if (type == 0x19) {
        sub_0806A22C(obj, o, 0x19, i, d);
    } else if (type == 0x1A) {
        o->x0C |= 0x80;
        sub_08065240(obj, o, 0x1A, i, d);
    } else if (type == 0x1B) {
        o->x0C |= 0x80;
        sub_080654AC(obj, o, 0x1B, i, d);
    } else if (type == 0x1C) {
        o->x0C |= 0x80;
        sub_08065730(obj, o, 0x1C, i, d);
    } else if (type == 0x21) {
        sub_080662AC(obj, o, 0x21, i, d);
    } else if (type == 0x22) {
        sub_08066444(obj, o, 0x22, i, d);
    } else if (type == 0x23) {
        sub_080665DC(obj, o, 0x23, i, d);
    } else if (type == 0x20) {
        sub_08066904(obj, o, 0x20, i, d);
    } else {

        if (gUnk_030009C0 != 0xA && type == 8)
            sub_0804EF98(o);
        obj->xA4 = 0;
        obj->xA8 = 0;
        obj->xA0 = 0;
        o->x00 = type;
        o->x04 = anim;
        o->x06 = d->x0A;
        OAM(o) = *a->x08;
        OAM(o).paletteNum = d->x06;
        OAM(o).x = o->x >> 8;
        OAM(o).y = o->y >> 8;
        o->x88 = a->x04;
        o->x94 = a->x0C;
        o->x8C = (u32)a->x08;
        o->x84 = (u32)a->x00;
        sub_0803DD20(o, a, 0);
    }

    o->x36 = 0;
    o->x0B = 0xFF;
    o->x43 = -1;
    if (type != 0x19)
        o->x34 = 4;
    o->x50 = 0;
    o->x4C = -1;
    o->x48 = -1;
    o->x0D = 1;
    if (a->x00->x08 & 0x40000000)
        o->x5C |= 0x40000000;
    if (gUnk_030009C0 == 0xD || gUnk_030009C0 == 5 || gUnk_030009C0 == 2) {
        if (o->x00 == 2 || o->x00 == 0x17) {
            gUnk_03001998 = o;
            o->x0C |= 0x80;
        }
    }
    gUnk_03001980++;
    if (o->x00 == 5) {
        o->x0C |= 0x80;
        gUnk_03001960 = o;
    } else if (o->x00 == 0x12) {
        gUnk_03001960 = o;
    } else if (o->x00 == 0x11) {
        o->x0C |= 0x80;
        gUnk_03001964 = o;
        /* the ROM passes anim as a full -1, not 0xFFFF: called through a prototype with an int anim */
        ((u8 (*)(u8, u8, s32, u16, u16))sub_080394A8)(0xFF, 9, -1, x, y);
    } else if (o->x00 == 0) {
        o->x0C |= 0x80;
        if (gUnk_03000B90.x20 & 2) {
            if (gUnk_03000B80 == 0) {
                u8 t = gUnk_03001BA0;
                u8 v = 4;
                if (t != 0)
                    v = t;
                gUnk_03001BA0 = o->x34 = v;
            } else {
                gUnk_03001BA0 = o->x34 = 6;
            }
        } else {
            o->x34 = 1;
            if (gUnk_030009C0 != 2 && (gUnk_03000B90.x20 & 8)) {
                o->x -= 0x1000;
                o->y -= 0x2000;
            }
        }
        sub_08038C4C();
        sub_0804EF38();
    }

    if (gUnk_03001D54 == 0) {
        if (type == 0x1A)
            sub_08038DF4(0xFF, 0x21, 0, x, y, gUnk_03001D54);
        else if (type == 0x1B)
            sub_08038DF4(0xFF, 0x22, 0, x, y, gUnk_03001D54);
        else if (type == 0x1C)
            sub_08038DF4(0xFF, 0x23, 0, x, y, gUnk_03001D54);
    }
    return i;
}
