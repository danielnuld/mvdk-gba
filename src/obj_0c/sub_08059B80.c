#include "player.h"

extern struct Player *gUnk_030019AC;
extern u8 gUnk_0300042E;
extern s32 gUnk_03000448;
extern u32 gUnk_0300044C;
extern s16 gUnk_03000440;
extern u16 gUnk_03000442;
struct Row {
    u8 x00;
    u8 x01;
    u8 pad_02[0x22];
};

extern struct Row gUnk_0851F440[];
extern struct Row gUnk_0854301C[];
extern u8 gUnk_0300042F;
extern u8 gUnk_08660EA8[];
extern u32 gUnk_03001A1C;
extern u8 gUnk_03000435;
extern u16 gUnk_03000428;
extern u8 gUnk_0300042A;
extern u8 gUnk_03000433;

u8 sub_0805A304(struct Player *o);
void sub_0805A594(struct Player *o);
void sub_08040FC0(s32 id, s32 x);
void sub_08071E14(u32);
u32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0804A644(struct Player *p, u16 anim, u8 flip, u8 palette, void *table);

#define RESET()     do {         q = &gUnk_03000448;         *q = -0x1400;         gUnk_03000440 = 0;         dst = &gUnk_0300044C;         *dst = sub_08071990(0x12, 0xC, 0x10, 0x40, 0, 0x80, 0);         sub_08040FC0(*dst, *q);     } while (0)

#define MOVE() \
    if (gUnk_03000448 < gUnk_030019AC->x) { \
        gUnk_03000448 += 0x110; \
        sub_08040FC0(gUnk_0300044C, gUnk_03000448); \
    } else if (gUnk_0300042E == 1) { \
        gUnk_0300042E = 2; \
        gUnk_03000440 = 0; \
        gUnk_03000442 = gUnk_0851F440[0].x01; \
        sub_08071E14(0x12); \
    }

void sub_08059B80(struct Player *o)
{
    u32 *dst;
    s32 *q;

    if (o->x04 == 1) {
        o->x54++;
        gPlayer->x99 = 0;
        if (sub_0805A304(o))
            return;
        if (gUnk_0300042E == 0 && o->x54 > 0xF9) {
            gUnk_0300042E = 1;
            RESET();
            return;
        }
        MOVE()
        gUnk_03000442--;
        if ((s16)gUnk_03000442 <= 0) {
            gUnk_03000440++;
            if (gUnk_0300042E == 1) {
                if (gUnk_03000440 > 0x17)
                    gUnk_03000440 = 0;
                gUnk_03000442 = gUnk_0854301C[gUnk_03000440].x01;
            } else if (gUnk_0300042E == 2) {
                if (gUnk_03000440 > 7)
                    gUnk_03000440 = 0;
                gUnk_03000442 = gUnk_0851F440[gUnk_03000440].x01;
            }
        }
        if (o->x0C & 1) {
            u16 t = o->x54;
            sub_0804A644(o, 2, o->x40, gUnk_0300042F, gUnk_08660EA8);
            o->x54 = t;
        }
    } else if (o->x04 == 2) {
        if ((o->x0C & 1) && o->x54 <= 0xF9) {
            o->x0C &= 0xFE;
            o->x02 = 0;
            sub_08071990(0x4B, 8, 0x10, 0x40, 0, 0x80, 0);
        }
        if (gUnk_0300042E == 0 && o->x54 > 0xF9) {
            gUnk_0300042E = 1;
            RESET();
            return;
        }
        MOVE()
        gUnk_03000442--;
        if ((s16)gUnk_03000442 <= 0) {
            gUnk_03000440++;
            if (gUnk_0300042E == 1) {
                if (gUnk_03000440 > 0x17)
                    gUnk_03000440 = 0;
                gUnk_03000442 = gUnk_0854301C[gUnk_03000440].x01;
            } else if (gUnk_0300042E == 2) {
                if (gUnk_03000440 > 7)
                    gUnk_03000440 = 0;
                gUnk_03000442 = gUnk_0851F440[gUnk_03000440].x01;
            } else {
                return;
            }
        }
        if (gUnk_0300042E == 2) {
            gUnk_03001A1C |= 0x2000;
            sub_0804A644(o, 3, o->x40, gUnk_0300042F, gUnk_08660EA8);
            gPlayer->x99 = 1;
            gUnk_0300042E = 0;
        }
    } else {
        u16 ax, bx;
        s32 d;

        ax = o->x + ((((s16 *)o->x64)[3] - ((s16 *)o->x64)[2]) >> 1);
        bx = gUnk_030019AC->x + ((((s16 *)gUnk_030019AC->x64)[3] - ((s16 *)gUnk_030019AC->x64)[2]) >> 1);
        if (sub_0805A304(o))
            return;
        if (gUnk_03000435 != 0)
            gUnk_03000435 ^= 1;
        if (gUnk_03000428 != 0)
            return;
        d = (s16)ax - (s16)bx;
        if ((u32)(d + 0xFFFFEFFF) <= 0xFFE) {
            gUnk_03000428 = 0xB4;
            gUnk_0300042A = 1;
            gUnk_03000433 = 1;
            sub_0805A594(o);
        } else if (d < -0x1000 && d > -0x2000) {
            gUnk_03000428 = 0xB4;
            gUnk_0300042A = 1;
            gUnk_03000433 = 0;
            sub_0805A594(o);
        }
    }
}
