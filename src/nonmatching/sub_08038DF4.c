/* NONMATCHING: logic transcribed from the ROM. Matches the ROM's shape for: slot search into a separate j (i = j / i = slot
   copy), `if (an != -1) { if (d->x0A <= an) return; } else anim = (u32)-(flag & 0x8000000) >> 31;`, &gPlayer[o->x3D]
   computed before the > 0x13 test, the recursive spawn duplicated per type (0x6C/0xC4, -1 through an s32 prototype),
   hitbox (o->hitbox, +0x68) per branch. Left: register allocation/frame (ROM 0x1c: anim, x, y on the stack, d in r8,
   i in sb, a in sl; ours keeps anim in sl, d in r7, frame 0x10) and the i/slot-copy join (ROM mov sb,r6 / mov r6,sb) */
#include "player.h"

struct AnimFrameHdr {
    u8 pad[8];
    u32 x08;
};

struct ObjAnim {
    struct AnimFrameHdr *x00;
    u32 x04;
    struct OamData *x08;
    u32 x0C;
    u8 pad10[8];
};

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

struct PlayerOam {
    u8 pad[0x7C];
    struct OamData oam;
};
#define OAM(o) (((struct PlayerOam *)(o))->oam)

struct Unk03001D70 {
    u8 pad[0x9A];
    u16 x9A;
    u16 x9C;
};

extern struct Unk03001D70 gUnk_03001D70;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03001980;
extern u8 gUnk_030019F8;
extern u8 gUnk_03001A2C;
extern u8 gUnk_03001920;
extern u8 gUnk_03001D00;
extern struct Player *gUnk_03001D10[3];
extern struct Player *gUnk_03001D50;
extern struct Player *gUnk_0300195C;
extern s8 gUnk_03000B80;
extern s32 gUnk_030009C0;

struct ObjDesc *sub_08038D1C(u8 type);
u8 sub_080394A8(u8, u8, s32, u16, u16);
void sub_0803DD20(struct Player *, struct ObjAnim *, u32);
void sub_0800249C(struct Player *);
void sub_0805B2E4(struct Player *);

#define SPECIAL(f) void f(struct Player *, struct Player *, u8, u8, struct ObjDesc *)
SPECIAL(sub_0806EDD0);
SPECIAL(sub_08067AB8);
SPECIAL(sub_080584BC);
SPECIAL(sub_080677CC);
SPECIAL(sub_08058610);
SPECIAL(sub_08067614);
SPECIAL(sub_08067938);
SPECIAL(sub_08058764);
SPECIAL(sub_0805A87C);
SPECIAL(sub_0805CAD4);
SPECIAL(sub_0805CDBC);
SPECIAL(sub_0805CC48);
SPECIAL(sub_08064A14);
SPECIAL(sub_08064E4C);
SPECIAL(sub_08068160);
SPECIAL(sub_080604C8);
SPECIAL(sub_0806062C);
SPECIAL(sub_080607B0);

u8 sub_08038DF4(u8 slot, u8 type, u16 anim, u16 x, u16 y, u32 f)
{
    struct ObjDesc *d;
    struct Player *o;
    struct ObjAnim *a;
    u8 i;
    s32 an;
    u8 s0 = slot;

    if (type == 1)
        return 0xFF;
    if (type == 10) {
        gUnk_03001D70.x9A = x - 0x10;
        gUnk_03001D70.x9C = y;
        return 0xFF;
    }
    if (type <= 0x31)
        return sub_080394A8(slot, type, (s16)anim, x, y);
    d = sub_08038D1C(type);
    if (d == 0)
        return 0xFF;
    if (slot > 0x13) {
        u8 j;

        if (type == 0xAA || type == 0xA3 || type == 0xB8 || type == 0x9E || type == 0x9F) {
            j = 0x13;
            if (gPlayer[0x13].x98 != 0) {
                for (;;) {
                    j = j - 1;
                    if (j == 0)
                        break;
                    if (gPlayer[j].x98 == 0)
                        break;
                }
            }
        } else {
            j = 1;
            if (gPlayer[1].x98 != 0) {
                for (;;) {
                    j = j + 1;
                    if (j > 0x13)
                        break;
                    if (gPlayer[j].x98 == 0)
                        break;
                }
            }
        }
        i = j;
    } else {
        i = s0;
    }
    if (i > 0x13)
        return 0xFF;
    an = (s16)anim;
    if (an != -1) {
        if (d->x0A <= an)
            return 0xFF;
    } else {
        anim = (u32)-(gUnk_03001A1C & 0x8000000) >> 31;
    }
    o = &gPlayer[i];
    o->x98 = 1;
    o->x99 = 1;
    o->xAC = d->x20;
    a = &d->x00[(s16)anim];
    o->x9A = 0;
    o->x3D = i;
    o->x64 = (u32)d->x14;
    o->x44 = d->x0C;
    o->x = (x << 8) - d->x1C;
    {
        s32 h;

        struct Player *q = &gPlayer[o->x3D];

        if (o->x3D > 0x13) {
            h = 0;
        } else {
            s16 *hb = (s16 *)q->x64;

            h = (((hb[1] - hb[0]) >> 8) + 7) >> 3;
        }
        o->y = (y << 8) - d->x1E + (h << 11);
    }
    o->x28 = o->x;
    o->x10 = o->x;
    o->x2C = o->y;
    o->x14 = o->y;
    o->x5C = 0;
    o->x60 = 0;
    o->x02 = 0;
    o->x08 = 0;
    o->x0C = 0;
    if (type == 0x6D) {
        o->x41 = gUnk_030019F8 * 60;
        gUnk_030019F8++;
    } else if (type == 0x74) {
        o->x41 = gUnk_03001A2C * 60;
        gUnk_03001A2C++;
    } else if (type == 0x75) {
        o->x41 = gUnk_03001920 * 60;
        gUnk_03001920++;
    }
    if (type == 0xB8) {
        sub_0806EDD0(o, o, 0xB8, (s16)anim, d);
    } else if (type == 0x9B) {
        if (gUnk_03000B80 == 5)
            sub_08067AB8(o, o, 0x9B, i, d);
        else
            sub_080584BC(o, o, 0x9B, i, d);
    } else if (type == 0x9C) {
        if (gUnk_03000B80 == 5)
            sub_080677CC(o, o, 0x9C, i, d);
        else
            sub_08058610(o, o, 0x9C, i, d);
    } else if (type == 0xC9) {
        sub_08067614(o, o, 0xC9, i, d);
    } else if (type == 0x9D) {
        if (gUnk_03000B80 == 5)
            sub_08067938(o, o, 0x9D, i, d);
        else
            sub_08058764(o, o, 0x9D, i, d);
    } else if (type == 0xA0) {
        sub_0805A87C(o, o, 0xA0, i, d);
    } else if (type == 0xAE) {
        sub_0805CAD4(o, o, 0xAE, i, d);
        gUnk_03001D00 |= 1;
    } else if (type == 0xCA) {
        sub_0805CDBC(o, o, 0xCA, i, d);
        gUnk_03001D00 |= 4;
    } else if (type == 0xAF) {
        sub_0805CC48(o, o, 0xAF, i, d);
    } else if (type == 0xC6) {
        sub_08064A14(o, o, 0xC6, i, d);
    } else if (type == 0xC7) {
        sub_08064E4C(o, o, 0xC7, i, d);
    } else if ((u8)(type + 0x79) < 2) {
        sub_08068160(o, o, type, i, d);
    } else if (type == 0xB1) {
        sub_080604C8(o, o, 0xB1, i, d);
        gUnk_03001D10[0] = o;
    } else if (type == 0xB3) {
        sub_0806062C(o, o, 0xB3, i, d);
        gUnk_03001D10[1] = o;
    } else if (type == 0xB5) {
        sub_080607B0(o, o, 0xB5, i, d);
        gUnk_03001D10[2] = o;
    } else {
        if (type == 0xB0) {
            gUnk_03001D00 |= 2;
        } else if ((u8)(type + 0x62) < 2) {
            sub_0805B2E4(o);
        } else if (type == 0xB2) {
            gUnk_03001D10[0] = o;
        } else if (type == 0xB4) {
            gUnk_03001D10[1] = o;
        } else if (type == 0xB6) {
            gUnk_03001D10[2] = o;
        } else if (type == 0xC8) {
            gUnk_03001D50 = o;
        } else if (type == 0xC0) {
            o->x90 = 0;
        } else if (type == 0xC1) {
            o->x0C |= 0x80;
        }
        o->xA4 = 0;
        o->xA8 = 0;
        o->xA0 = f;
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
        if (a->x00->x08 & 0x40000000)
            o->x5C |= 0x40000000;
    }
    o->x36 = 0;
    *(u16 *)((u8 *)o + 0x38) = 0;
    o->x30 = 0;
    o->x32 = 0;
    o->x90 = 0;
    o->x92 = 0;
    o->x0B = 0xFF;
    o->x43 = -1;
    o->x34 = 0;
    o->x50 = 0;
    o->x34 = 4;
    o->x4C = -1;
    o->x48 = -1;
    o->x0D = 1;
    gUnk_03001980++;
    if (gUnk_030009C0 == 0xD || gUnk_030009C0 == 5 || gUnk_030009C0 == 2) {
        u8 r;

        if (o->x00 == 0x6C) {
            r = ((u8 (*)(u8, u8, s32, u16, u16, u32))sub_08038DF4)(0xFF, 0x73, -1, x + 0xC, y + 0x28, 0);
            o->x48 = r;
            gPlayer[r].x48 = o->x3D;
        } else if (o->x00 == 0xC4) {
            r = ((u8 (*)(u8, u8, s32, u16, u16, u32))sub_08038DF4)(0xFF, 0xC5, -1, x, y + 0x28, 0);
            o->x48 = r;
            gPlayer[r].x48 = o->x3D;
        } else if (o->x00 == 0xA3) {
            gUnk_0300195C = o;
        } else if (o->x00 == 0xBF) {
            sub_0800249C(o);
        }
    }
    if (o->x00 == 0xA3) {
        s16 *hb = (s16 *)o->hitbox;

        o->boxLeft = o->x + hb[2] + o->x30 - 0xC00;
        o->boxRight = o->x + hb[3] + o->x30 + 0xC00;
        o->boxTop = o->y + hb[0] + o->x32;
        o->boxBottom = o->y + hb[1] + o->x32;
    } else {
        s16 *hb = (s16 *)o->hitbox;

        o->boxLeft = o->x + hb[2] + o->x30;
        o->boxRight = o->x + hb[3] + o->x30;
        o->boxTop = o->y + hb[0] + o->x32;
        o->boxBottom = o->y + hb[1] + o->x32;
    }
    return i;
}
