#include "player.h"

extern struct Player *gUnk_030019AC;
extern u8 gUnk_030004E8;
extern s32 gUnk_030004F8;
extern u32 gUnk_03000504;
extern s16 gUnk_030004F0;
extern u16 gUnk_030004F2;
struct Row {
    u8 x00;
    u8 x01;
    u8 pad_02[0x22];
};

extern struct Row gUnk_0851F440[];
extern struct Row gUnk_0854301C[];
extern u8 gUnk_030004E9;
extern u8 gUnk_086622A8[];
extern u32 gUnk_03001A1C;
extern u16 gUnk_03000508;
extern u16 gUnk_03000516;
extern u16 gUnk_03000514;
extern u8 gUnk_0300050B;
extern u8 gUnk_0300050A;

u8 sub_0805C718(struct Player *o);
void sub_08040FC0(s32 id, s32 x);
void sub_08071E14(u32);
void sub_080410B4(s32 slot, s32 sound, s32 c);
u32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

#define RESET()     do {         q = &gUnk_030004F8;         *q = -0x1400;         gUnk_030004F0 = 0;         dst = &gUnk_03000504;         *dst = sub_08071990(0x12, 0xC, 0x10, 0x40, 0, 0x80, 0);         sub_08040FC0(*dst, *q);     } while (0)

#define MOVE() \
    if (gUnk_030004F8 < gUnk_030019AC->x) { \
        gUnk_030004F8 += 0x110; \
        sub_08040FC0(gUnk_03000504, gUnk_030004F8); \
    } else if (gUnk_030004E8 == 1) { \
        gUnk_030004E8 = 2; \
        gUnk_030004F0 = 0; \
        gUnk_030004F2 = gUnk_0851F440[0].x01; \
        sub_08071E14(0x12); \
    }

void sub_0805BCAC(struct Player *o)
{
    u32 *dst;
    s32 *q;

    if (o->x04 == 1) {
        o->x54++;
        gPlayer->x99 = 0;
        if (sub_0805C718(o))
            return;
        if (gUnk_030004E8 == 0 && o->x54 > 0xF9) {
            gUnk_030004E8 = 1;
            RESET();
            return;
        }
        MOVE()
        gUnk_030004F2--;
        if ((s16)gUnk_030004F2 <= 0) {
            gUnk_030004F0++;
            if (gUnk_030004E8 == 1) {
                if (gUnk_030004F0 > 0x17)
                    gUnk_030004F0 = 0;
                gUnk_030004F2 = gUnk_0854301C[gUnk_030004F0].x01;
            } else if (gUnk_030004E8 == 2) {
                if (gUnk_030004F0 > 7)
                    gUnk_030004F0 = 0;
                gUnk_030004F2 = gUnk_0851F440[gUnk_030004F0].x01;
            }
        }
        if (o->x0C & 1) {
            u16 t = o->x54;
            sub_0804A644(o, 2, o->x40, gUnk_030004E9, gUnk_086622A8);
            o->x54 = t;
        }
    } else if (o->x04 == 2) {
        if ((o->x0C & 1) && o->x54 <= 0xF9) {
            o->x0C &= 0xFE;
            o->x02 = 0;
            sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        }
        if (gUnk_030004E8 == 0 && o->x54 > 0xF9) {
            gUnk_030004E8 = 1;
            RESET();
            return;
        }
        MOVE()
        gUnk_030004F2--;
        if ((s16)gUnk_030004F2 <= 0) {
            gUnk_030004F0++;
            if (gUnk_030004E8 == 1) {
                if (gUnk_030004F0 > 0x17)
                    gUnk_030004F0 = 0;
                gUnk_030004F2 = gUnk_0854301C[gUnk_030004F0].x01;
            } else if (gUnk_030004E8 == 2) {
                if (gUnk_030004F0 > 7)
                    gUnk_030004F0 = 0;
                gUnk_030004F2 = gUnk_0851F440[gUnk_030004F0].x01;
            } else {
                return;
            }
        }
        if (gUnk_030004E8 == 2) {
            gUnk_03001A1C |= 0x2000;
            sub_0804A644(o, 3, o->x40, gUnk_030004E9, gUnk_086622A8);
            gPlayer->x99 = 1;
            gUnk_030004E8 = 0;
        }
    } else {
        if (sub_0805C718(o))
            return;
        if (gUnk_03000508 != 0)
            return;
        if (gUnk_03000516 != 0)
            gUnk_03000508 = 0x1E;
        else
            gUnk_03000508 = gUnk_03000514;
        if (gUnk_0300050B != 0) {
            sub_080410B4(o->x3D, 0xF6, 0);
            sub_0804A644(o, 7, 0, gUnk_030004E9, gUnk_086622A8);
        } else if (gUnk_0300050A != 0) {
            sub_0804A644(o, 6, 0, gUnk_030004E9, gUnk_086622A8);
        } else {
            sub_0804A644(o, 8, 1, gUnk_030004E9, gUnk_086622A8);
        }
    }
}
