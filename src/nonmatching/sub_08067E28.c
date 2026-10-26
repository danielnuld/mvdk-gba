/* NONMATCHING: only registers differ: the hit-box locals get r5/ip swapped (ROM: left=ip, top=r5) */
#include "player.h"

struct Item {
    u32 x00;
    u32 x04;
    u32 x08;
    u32 x0C;
};

struct Cur {
    u8 pad_00[4];
    u16 x04;
    u8 pad_06[0x37];
    u8 x3D;
    u8 pad_3E[2];
    s8 x40;
    u8 pad_41[7];
    u32 x48;
    u8 pad_4C[0x10];
    u32 x5C;
    u8 pad_60[0x24];
    struct Item *x84;
};

struct Res {
    u8 pad_00[0x13];
    u8 x13;
    u8 x14;
    u8 x15;
    u8 x16;
};

extern s16 gUnk_030012E4;
extern u32 gUnk_030019A0;
extern u32 gUnk_03001A1C;
extern u8 gUnk_030019A8;
extern u8 gUnk_03001978;
extern struct Cur *gUnk_030019AC;
extern struct Res *gUnk_030006E4;
extern u8 gUnk_08665968[];

void sub_08039B64(u32 slot);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_08038DF4(u32 a, u32 b, u32 c, u16 x, u16 y, u32 f);
void sub_0804A748(void *r, struct Player *p, s32 id, s32 flip, s32 pal, void *table);

#define SPAWN(id, flip, f) \
    sub_0804A748((u8 *)gUnk_030006E4 + 0x18, o, id, flip, gUnk_030006E4->f, gUnk_08665968)

void sub_08067E28(struct Player *o)
{
    if (o->x54 > 199) {
        sub_08039B64(o->x3D);
        return;
    }
    if (o->y >> 8 >= gUnk_030012E4) {
        sub_08039B64(o->x3D);
        return;
    }
    if (gUnk_030019A0 & 0x40000) {
        SPAWN(0xD, 0, x14);
        return;
    }
    if (o->x54 == 0xF && o->x04 == 4)
        o->x5C = 0;
    if (o->x4C == 0) {
        if ((u16)(gUnk_030019AC->x04 - 0xF4) <= 0x2B || (s16)gUnk_030019AC->x04 == 0x19
            || (s16)gUnk_030019AC->x04 == 0x1A || (u16)(gUnk_030019AC->x04 - 0x19A) <= 3
            || (u16)(gUnk_030019AC->x04 - 0x1B) <= 7) {
            sub_080410B4(gUnk_030019AC->x3D, 0x75, 0);
            if (o->x04 == 4) {
                if (gUnk_030019AC->x40 == 0)
                    SPAWN(8, 0, x13);
                else
                    SPAWN(8, 1, x13);
                o->x5C = 0;
            } else if (o->x04 == 5) {
                if (gUnk_030019AC->x40 == 0)
                    SPAWN(9, 0, x14);
                else
                    SPAWN(9, 1, x14);
            } else if (o->x04 == 6) {
                if (gUnk_030019AC->x40 == 0)
                    SPAWN(10, 0, x15);
                else
                    SPAWN(10, 1, x15);
            } else {
                if (gUnk_030019AC->x40 == 0)
                    SPAWN(11, 0, x16);
                else
                    SPAWN(11, 1, x16);
            }
            return;
        }
        sub_080410B4(gUnk_030019AC->x3D, 0x49, 0);
        gUnk_03001A1C |= 0x10000000;
        if (gUnk_030019AC->x84->x0C & 0x4000)
            gUnk_030019A8 = 1;
        else
            gUnk_03001978 = 3;
        sub_08039B64(o->x3D);
        return;
    }
    if (gUnk_030019AC->x5C & 0x2000000) {
        struct Player *q = &gPlayer[gUnk_030019AC->x48];
        s32 l = o->boxLeft, r = o->boxRight, t = o->boxTop, b = o->boxBottom;
        s16 *hb = (s16 *)q->hitbox;
        s32 ql = q->x + hb[2];
        s32 qr = q->x + hb[3];
        s32 qt = q->y + hb[0];
        s32 qb = q->y + hb[1];

        if (r > ql && l < qr && t < qb && b > qt) {
            gUnk_03001978 = 1;
            sub_08039B64(o->x3D);
            return;
        }
    }
    if (((o->x5C & 0xF0) >> 4) & 4) {
        sub_080410B4(o->x3D, 0xB8, 0);
        sub_08038DF4(0xFF, 0xB0, 0, (o->x >> 8) + 8, (o->y >> 8) + 8, 0);
        sub_08039B64(o->x3D);
    }
}
