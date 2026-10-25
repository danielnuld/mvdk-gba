#include "player.h"

struct ActList {
    u8 pad_00[0xC];
    u32 xC;
};

extern s16 gUnk_030012E4;
extern u32 gUnk_030019A0;
extern u32 gUnk_03001A1C;
extern s32 gUnk_03000B6C;
extern u8 gUnk_03000420;
extern u8 gUnk_03000421;
extern u8 gUnk_03000422;
extern u8 gUnk_03001978;
extern u8 gUnk_030019A8;
extern s8 gUnk_03001C7C;
extern u32 gUnk_03000B90[];
extern u8 gUnk_08660A68[];
extern struct Player *gUnk_030019AC;

void sub_08039B64(u8 slot);
void sub_080410B4(s32 slot, s32 sound, s32 c);
void sub_08031A64(u32 a, s32 x, s32 y);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

#define PICK_ANIM(o)                                                                  \
    if ((o)->x04 == 3) {                                                              \
        if (gUnk_030019AC->x40 == 0)                                                  \
            sub_0804A644(o, 6, 0, gUnk_03000420, gUnk_08660A68);                      \
        else                                                                          \
            sub_0804A644(o, 6, 1, gUnk_03000420, gUnk_08660A68);                      \
    } else if ((o)->x04 == 5) {                                                       \
        if (gUnk_030019AC->x40 == 0)                                                  \
            sub_0804A644(o, 8, 0, gUnk_03000422, gUnk_08660A68);                      \
        else                                                                          \
            sub_0804A644(o, 8, 1, gUnk_03000422, gUnk_08660A68);                      \
    } else if (gUnk_030019AC->x40 == 0)                                               \
        sub_0804A644(o, 7, 0, gUnk_03000421, gUnk_08660A68);                          \
    else                                                                              \
        sub_0804A644(o, 7, 1, gUnk_03000421, gUnk_08660A68);

void sub_08058998(struct Player *o)
{
    struct Player *p;
    s16 *hb;
    s32 r, t, l, b, pl, pr, pt, pb;

    if (o->x54 > 0xC7 || (o->y >> 8) >= gUnk_030012E4)
        goto kill;
    if (gUnk_030019A0 & 0x40000) {
        sub_0804A644(o, 0xC, 0, gUnk_03000420, gUnk_08660A68);
        return;
    }
    if (o->x4C != 0)
        goto coll;
    if (((struct ActList *)gUnk_030019AC->x84)->xC & 0x10) {
        sub_080410B4(gUnk_030019AC->x3D, 0x75, 0);
        sub_08031A64(gPlayer[o->x3D].xAC, (o->x >> 8) + 8, (o->y >> 8) - 8);
        gUnk_03000B6C += gPlayer[o->x3D].xAC;
        PICK_ANIM(o)
        return;
    }
    if ((u16)(gUnk_030019AC->x04 - 0x19) <= 9) {
        sub_080410B4(gUnk_030019AC->x3D, 0x75, 0);
        PICK_ANIM(o)
        return;
    }
    if (gUnk_030019AC->x5C & 0x2000000) {
        gUnk_03001C7C = 1;
        gUnk_03001978 = 1;
    } else {
        if (gUnk_03000B90[8] & 2)
            sub_080410B4(gUnk_030019AC->x3D, 0x10, 0);
        gUnk_03001C7C = 1;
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
    }
kill:
    sub_08039B64(o->x3D);
    return;
coll:
    if (gUnk_030019AC->x5C & 0x2000000) {
        p = &gPlayer[gUnk_030019AC->x48];
        l = o->boxLeft;
        r = o->boxRight;
        t = o->boxTop;
        b = o->boxBottom;
        hb = (s16 *)p->hitbox;
        pr = p->x + hb[2];
        pl = p->x + hb[3];
        pb = p->y + hb[0];
        pt = p->y + hb[1];
        if (r > pr && l < pl && t < pt && b > pb) {
            gUnk_03001C7C = 1;
            gUnk_03001978 = 1;
            sub_08039B64(o->x3D);
        }
    }
}
