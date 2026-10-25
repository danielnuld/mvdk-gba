/* NONMATCHING: same size, one instruction out of place. At 0803A21A (the gUnk_03000C2C(o, i + 1) call in the
 * second object loop) the ROM moves the second argument (mov r1, sb) before loading the function pointer
 * (ldr r2, [r0]); ours moves it after mov r0, r8. Everything else is byte-identical. */
#include "player.h"

/* +7C: the object's OAM attributes (attr0 low byte = Y, attr1 = X:9 ... hflip at bit 12) */
struct ObjOam {
    u8 pad_00[0x7C];
    u32 y:8;
    u32 affineMode:2;
    u32 objMode:2;
    u32 mosaic:1;
    u32 bpp:1;
    u32 shape:2;
    u32 x:9;
    u32 unk25:3;
    u32 hflip:1;
    u32 vflip:1;
    u32 size:2;
};
#define OAMY(p) (((struct ObjOam *)(p))->y)
#define A1(p) ((struct ObjOam *)(p))

/* +88: the animation frames (0x24 bytes each), indexed by +02 */
struct ObjFrame {
    u8 x00;
    u8 x01;
    s8 x02;
    s8 x03;
    u8 pad_04[0x20];
};
#define FRAMES(p) ((struct ObjFrame *)(p)->x88)
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define HITBOX(p) ((s16 *)(p)->hitbox)

struct Unk84 {
    u8 pad_00[0x8];
    u32 x08;
    u32 x0C;
};

struct Unk03000B90 {
    u8 pad_00[0x12];
    s16 x12;
    u8 pad_14[0xC];
    u32 x20;
};

extern u32 gUnk_030009C0;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03001A38;
extern s8 gUnk_03000B80;
extern u8 gUnk_03001A00;
extern u8 gUnk_030019E8;
extern u8 gUnk_030019B0;
extern u8 gUnk_03001994;
extern u8 gUnk_0300199C;
extern u8 gUnk_0300197C;
extern u8 gUnk_030019EC;
extern u32 gUnk_030019A0;
extern struct Unk03000B90 gUnk_03000B90;
extern u32 gUnk_03001938;
extern void (*gUnk_030009F4)(void);
extern u8 gUnk_03001A60;
extern u8 gUnk_0300198C;
extern u16 *gUnk_03001A54;
extern u32 gUnk_03001958;
extern s16 gUnk_03001724;
extern u8 gUnk_03001B68;
extern u8 gUnk_03001B64;
extern u8 gUnk_03001B50;
extern u32 gUnk_03001A58;
extern u8 gUnk_03001950;
extern void (*gUnk_03000C2C)(struct Player *, s32);
extern struct Player *gUnk_030019AC;

void sub_080070E8(u32, u32);
void sub_0806BC40(void);
void sub_0804AB60(void);
void sub_0805B674(void);
void sub_0805B8B8(void);
void sub_080703D4(void);
void sub_08070710(void);
void sub_08003EBC(u8);
void sub_0803AA74(void);
void sub_08041688(void);
void sub_0805DFB0(void);
void sub_08055A34(void);
void sub_0800EE70(void);
void sub_0800991C(void);
void sub_0803A884(struct Player *);
void sub_08040C00(struct Player *);
u32 sub_080721A8(u32);
u32 sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_08071D28(u32, s32, u32);
void sub_08071D9C(u32);
void sub_0803DBF0(struct Player *);
void sub_0803F560(struct Player *);
void sub_080415C8(void);
void sub_0803FA50(struct Player *, s16);
void sub_08040144(struct Player *);
void sub_0803FE08(struct Player *);
void sub_0803FFFC(struct Player *);
void sub_080404D0(struct Player *);
void sub_0803FAFC(struct Player *);
void sub_08041F70(void);
void sub_08042614(void);
void sub_08042920(void);

void sub_08039C44(void)
{
    struct Player *o = gPlayer;
    struct Player *p;
    u8 i;
    s16 dx;
    s32 pan;
    s32 xs;
    u16 xs16;
    s16 *hb;
    struct Unk84 *q;

    if ((gKeysHeld & 0x300) == 0x300 && gUnk_030009C0 != 5 && (gUnk_03001A1C & 0x2000)) {
        gUnk_03001A38 = 1;
        sub_080070E8(0x21, 0);
        return;
    }
    if (gUnk_03000B80 == 5)
        sub_0806BC40();
    sub_0804AB60();
    if (gUnk_03001A00) {
        if (gUnk_030019E8)
            sub_0805B674();
        if (gUnk_030019B0)
            sub_0805B8B8();
        if (gUnk_03001994)
            sub_080703D4();
        if (gUnk_0300199C)
            sub_08070710();
    }
    if (gUnk_0300197C != 0) {
        if (--gUnk_0300197C == 0)
            sub_08003EBC(gUnk_030019EC);
    }
    sub_0803AA74();
    sub_08041688();
    gUnk_030019A0 &= ~0x20000;
    if (gUnk_03000B90.x12 == 3 && (gUnk_03000B90.x20 & 2))
        sub_0805DFB0();
    if (gUnk_030009C0 != 10) {
        if (gUnk_03001938 & 0x10000) {
            sub_08055A34();
            gUnk_03001938 &= ~0x10000;
        }
        gUnk_030009F4();
        if (gUnk_030009C0 == 5)
            sub_0800EE70();
        else
            sub_0800991C();
    }

    if (gUnk_03001A60 != 0) {
        if (!(gUnk_03001A1C & 0x100000))
            gUnk_03001A60--;
        if (gUnk_03001A60 == 0) {
            gUnk_03001A1C &= ~0x1000;
            gUnk_03001938 &= ~0x2000;
        }
    } else {
        gUnk_03001938 &= ~0x2000;
        if (gUnk_0300198C)
            gUnk_0300198C--;
    }

    for (i = 0; i < 20; i++, o++) {
        if (o->x98 != 1)
            continue;
        if (o->x9A & 1)
            continue;
        if (o->xA4) {
            ((void (*)(struct Player *))o->xA4)(o);
            continue;
        }
        p = o;
        if (!(gUnk_03001A1C & 0x80000) && p->x00 > 0x31) {
            o->x30 = o->x32 = 0;
            if (o->x00 == 0xA3) {
                o->boxLeft = o->x + HITBOX(o)[2] + -0xC00;
                o->boxRight = o->x + HITBOX(o)[3] + 0xC00;
                o->boxTop = o->y + HITBOX(o)[0];
                o->boxBottom = o->y + HITBOX(o)[1];
            } else {
                o->boxLeft = o->x + HITBOX(o)[2];
                o->boxRight = o->x + HITBOX(o)[3];
                o->boxTop = o->y + HITBOX(o)[0];
                o->boxBottom = o->y + HITBOX(o)[1];
            }
            continue;
        }
        if (p->x0C & 2)
            p->x0C |= 0x40;
        if (!(gUnk_03001A1C & 0x105300)) {
            if (gUnk_03001A54[i] != 0)
                gUnk_03001A54[i]--;
        }
        if (i == 0 && (gUnk_03001A1C & 1) && gUnk_03001A54[gUnk_03001958] == 0)
            gUnk_03001A1C |= 2;

        if (p->x5C & 0x4000000) {
            if (p->x00 == 4) {
                p->boxLeft = (A1(p)->x << 8) + HITBOX(p)[2];
                p->boxRight = (A1(p)->x << 8) + HITBOX(p)[3];
                if (FRAMES(p)[p->x02].x03 == 0) {
                    p->boxTop = p->y + HITBOX(p)[0];
                    p->boxBottom = p->y + HITBOX(p)[1];
                } else {
                    p->boxTop = p->y + HITBOX(p)[0] + -0x1000;
                    p->boxBottom = p->y + HITBOX(p)[1] + -0x1000;
                }
                continue;
            }
            p->boxLeft = p->x + HITBOX(p)[2] + p->x30;
            p->boxRight = p->x + HITBOX(p)[3] + p->x30;
            p->boxTop = p->y + HITBOX(p)[0] + p->x32;
            p->boxBottom = p->y + HITBOX(p)[1] + p->x32;
        } else {
            if (gUnk_03001A1C & 0x2000)
                sub_0803A884(p);
            if (gUnk_03001A00)
                p->x30 += p->x36;
            sub_08040C00(p);
            if (o->x46 != 0) {
                if (gUnk_03001A00) {
                    s32 sx = (o->x >> 8) - gUnk_03001724;

                    if (sx < 0)
                        sx = 0;
                    if (sx > 0xF0)
                        sx = 0xF0;
                    pan = (sx + 8) >> 1;
                    if (sub_080721A8(o->x9C))
                        o->x9C = sub_08071990(o->x46 - 1, 0x14, 0x10, (u8)pan, 0, 0x80, 0);
                    sub_08071D28(o->x9C, pan, 0);
                } else if (o->x9C != -1) {
                    sub_08071D9C(o->x9C);
                    o->x9C = -1;
                }
            }
            if (!(gUnk_03001A1C & 0x1000))
                p->x54 = (p->x54 + 1) & 0x7FFF;
            sub_0803DBF0(p);
            if (p->x5C & 0x2000000)
                sub_0803F560(p);
            if (p->x00 == 0x6C || p->x00 == 0xC4) {
                if (gUnk_03001B68 && gUnk_03001B64 && !gUnk_03001B50 && gUnk_03001B64 == p->x48)
                    dx = p->x - gPlayer[p->x48].x + 0xC00;
                gPlayer[p->x48].x = p->x + 0xC00;
                gPlayer[p->x48].y = p->y + 0x2000;
            }
            p->x0B = 0xFF;
            p->x42 = 0;
            p->x0F = 0;
            if (p->x00 == 0xA3) {
                hb = HITBOX(p);
                p->boxLeft = p->x + hb[2] + p->x30 + -0xC00;
                p->boxRight = p->x + hb[3] + p->x30 + 0xC00;
                p->boxTop = p->y + hb[0] + p->x32;
                p->boxBottom = p->y + hb[1] + p->x32;
            } else {
                hb = HITBOX(p);
                p->boxLeft = p->x + hb[2] + p->x30;
                p->boxRight = p->x + hb[3] + p->x30;
                p->boxTop = p->y + hb[0] + p->x32;
                p->boxBottom = p->y + hb[1] + p->x32;
            }
        }
    }

    if ((gUnk_03001A1C & 0x4000) && !(gUnk_03000B90.x20 & 1))
        return;
    if (!(gUnk_03001A1C & 0x1000))
        sub_080415C8();
    gUnk_03001A58 = 0x6400;
    gUnk_03001950 = 0;

    if (gUnk_03001A1C & 0x2000) {
        for (i = 0, o = gPlayer; i < 20; i++, o++) {
            if (o->x98 != 1)
                continue;
            p = o;
            gUnk_03000C2C(o, i + 1);
            if (o->x4C == gUnk_03001958) {
                u32 d = ABS(o->x - gUnk_030019AC->x);

                if (d < gUnk_03001A58)
                    gUnk_03001950 = o->x3D;
            }
            if (A1(p)->hflip)
                A1(p)->x = (u16)((p->x >> 8) - FRAMES(p)[p->x02].x02);
            else {
                s32 t = p->x >> 8;
                A1(p)->x = (u16)(FRAMES(p)[p->x02].x02 + t);
            }
            OAMY(p) = (p->y >> 8) + FRAMES(p)[p->x02].x03;
            if (p->x00 == 0) {
                if ((u16)(p->x04 - 0x19E) <= 1) {
                    A1(p)->x -= 0x10;
                    OAMY(p) -= 0x20;
                }
            } else if (p->x00 == 8 && p->x04 == 7) {
                A1(p)->x -= 0x10;
            }
            if (gUnk_03001B68 && gUnk_03001B64 && !gUnk_03001B50 && gUnk_03001B64 == p->x3D)
                sub_0803FA50(&gPlayer[gUnk_03001B64], dx);
            q = (struct Unk84 *)p->x84;
            if (q->x0C & 0x20)
                sub_08040144(p);
            else if (q->x08 & 0x8000)
                sub_0803FE08(p);
            else if (q->x08 & 0x8000000)
                sub_0803FFFC(p);
            else if (q->x08 & 0x40)
                sub_080404D0(p);
            if (gUnk_03001A00)
                p->x30 -= p->x36;
            p->x36 = 0;
            if (p->x5C & 0x2000)
                sub_0803FAFC(p);
        }
    } else {
        for (i = 0, o = gPlayer; i < 20; i++, o++) {
            if (o->x98 != 1)
                continue;
            p = o;
            if (A1(o)->hflip) {
                A1(o)->x = (u16)((p->x >> 8) - FRAMES(o)[p->x02].x02);
            } else {
                s32 t = o->x >> 8;
                A1(o)->x = (u16)(FRAMES(o)[o->x02].x02 + t);
            }
            OAMY(p) = (p->y >> 8) + FRAMES(p)[p->x02].x03;
        }
    }

    sub_08041F70();
    if (gUnk_03000B90.x20 & 1)
        sub_08042614();
    else if (gUnk_03000B80 == 1 && !(gUnk_03000B90.x20 & 2))
        sub_08042920();
}
