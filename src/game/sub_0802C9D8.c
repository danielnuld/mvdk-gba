#include "player.h"

struct Ent {
    s32 x00;
    s32 x04;
    s16 x08;
    s16 x0A;
    u16 x0C;
    u16 x0E;
    u8 pad[8];
};

struct Sel {
    u8 pad[0x10];
    s16 x10;
    s16 x12;
};

extern struct Sel gUnk_03000B90;
extern u32 gUnk_03001A1C;
extern u8 gUnk_030009D0;
extern struct Player *gUnk_03000D7C;
extern u8 gUnk_03000D84;
extern s32 gUnk_03000D54;
extern s32 gUnk_03000D64;
extern s32 gUnk_03000D50;
extern u16 gUnk_03000D68;
extern u8 gUnk_03000D80;
extern struct Ent *gUnk_03000D78;
extern s32 gUnk_03000D60;
extern s32 gUnk_03000D70;
extern u16 gUnk_030009E0;
extern struct Player *gUnk_03000DA0[];
extern s32 gUnk_03000D6C;
extern struct Player *gUnk_030019AC;
extern u16 gUnk_03000DC8;
extern s16 gUnk_0807C83A[];
extern u8 *gUnk_03000D88;

void sub_0804138C(u32, u32, u32, u32);

void sub_0802C9D8(void)
{
    if (gUnk_03000B90.x12 == 2 && (gUnk_03001A1C & 0x2000) && (gUnk_030009D0 & 0x10)) {
        struct Player *obj = gUnk_03000D7C;

        if (obj != 0) {
            s32 lim;

            if (gUnk_03000D54 > (lim = gUnk_03000D64 - 0x500)) {
                if ((u8)(gUnk_03000D84 - 2) <= 1)
                    obj->y = gUnk_03000D50 - 0x500;
                else
                    obj->y = lim;
            } else {
                obj->y = gUnk_03000D54;
            }
        }
        switch (gUnk_03000D84) {
        case 0:
            if (gUnk_030009D0 & 8) {
                u32 n = gUnk_03000D68 + 1;

                gUnk_03000D68 = n;
                if ((u16)n >= gUnk_03000D78[gUnk_03000D80].x0C) {
                    gUnk_03000D84 = 1;
                    gUnk_03000D60 = gUnk_03000D78[gUnk_03000D80].x00;
                    gUnk_03000D70 = (gUnk_030009E0 << 8) - gUnk_03000D78[gUnk_03000D80].x04;
                    gUnk_03000D64 = gUnk_030009E0 << 8;
                    gUnk_03000D7C = gUnk_03000DA0[gUnk_03000D80];
                    gUnk_03000D54 = gUnk_03000D7C->y;
                    gUnk_03000D6C = gUnk_030019AC->y;
                }
            }
            break;
        case 1: {
            s32 v;

            gUnk_03000D64 -= gUnk_03000D78[gUnk_03000D80].x08;
            v = gUnk_03000D64;
            if (v < gUnk_03000D70 + 0x800) {
                gUnk_03000D84 = 2;
                gUnk_03000D68 = 0;
                gUnk_03000D50 = v;
                gUnk_03000DC8 = 0;
            }
            break;
        }
        case 2: {
            u32 n = gUnk_03000D68 + 1;

            gUnk_03000D68 = n;
            if (gUnk_03000DC8 > 9) {
                gUnk_03000DC8 = 9;
                if ((u16)n >= gUnk_03000D78[gUnk_03000D80].x0E) {
                    gUnk_03000D84 = 3;
                    gUnk_03000D68 = 2;
                }
            } else {
                gUnk_03000D50 -= gUnk_0807C83A[gUnk_03000DC8];
            }
            gUnk_03000DC8++;
            break;
        }
        case 3:
            gUnk_03000D50 += 0x20 + gUnk_03000D78[gUnk_03000D80].x0A;
            gUnk_03000D64 += gUnk_03000D78[gUnk_03000D80].x0A;
            if (gUnk_03000D64 > (gUnk_030009E0 << 8)) {
                gUnk_03000D64 = (gUnk_030009E0 + 8) << 8;
                gUnk_03000D68 = 0;
                if (gUnk_030009D0 & 8) {
                    gUnk_03000D84 = 0;
                    gUnk_03000D80++;
                    if (gUnk_03000D80 >= gUnk_03000D88[gUnk_03000B90.x10])
                        gUnk_03000D80 = 0;
                } else {
                    sub_0804138C(0xC, 0, (u16)(gUnk_03000D7C->x >> 8), (u16)(gUnk_03000D7C->y >> 8));
                    gUnk_03000D84 = 4;
                }
            }
            break;
        case 4: {
            s32 a, b, d;

            gUnk_03000D50 += gUnk_03000D78[gUnk_03000D80].x0A;
            a = gUnk_03000D7C->x >> 8;
            b = gUnk_03000D78[gUnk_03000D80].x00 >> 8;
            d = a - b;
            if (d >= 0 ? d > 8 : b - a > 8) {
                gUnk_03000D84 = 0;
                gUnk_03000D7C = 0;
            }
            break;
        }
        }
    }
}
