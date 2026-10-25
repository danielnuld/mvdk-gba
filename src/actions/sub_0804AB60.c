#include "player.h"

struct ActionList {
    u8 pad_00[0xC];
    u32 x0C;
};

struct Unk03000368 {
    u8 pad_00[0x8];
    u8 x08;
    u8 x09;  /* frame */
    u8 x0A;  /* frame count */
    u8 x0B;  /* frame timer */
};

extern struct { u8 pad[0x20]; u32 x20; } gUnk_03000B90;
extern struct Unk03000368 gUnk_03000368;
extern s16 gUnk_03000378;
extern u16 gUnk_0300037A;
extern s8 gUnk_03000394;
extern s8 gUnk_03000395;
extern u8 gUnk_03001B90;
extern u8 gUnk_03000A10[];
extern struct Player *gUnk_03001BB0[];
extern u8 gUnk_03001BC8;
extern u8 gUnk_03001BCC;
extern s32 gUnk_030009C0;
extern u32 gUnk_030019A0;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03001A60;
extern struct Player *gUnk_030019AC;

void sub_0806F898(void);
void sub_0806FDA4(void);
void sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_08071E14(u32);
void sub_08071E7C(u32, u32);
void sub_0804A8E8(void);
void sub_0804EF38(void);

void sub_0804AB60(void)
{
    s16 i;

    if (!(gUnk_03000B90.x20 & 1)) {
        gUnk_03000368.x08 = 0;
        return;
    }
    if (gUnk_03001B90 != 0) {
        if (gUnk_03001B90 == 1) {
            gUnk_03000A10[0x30] = 0;
            sub_0806F898();
            gUnk_03001B90 = 2;
            return;
        }
        sub_0806FDA4();
        if (gUnk_03001B90 == 0) {
            for (i = 0; i < gUnk_03001BC8; i++)
                gUnk_03001BB0[i]->x99 = 1;
            gUnk_0300037A = gUnk_03001BC8 * 0x32;
            if (gUnk_030009C0 != 5 && gUnk_030009C0 != 2)
                sub_08071990(0x15, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_08071E14(0x12);
        }
        if (gUnk_030009C0 == 5 || gUnk_030009C0 == 2)
            sub_08071E7C(0xB, 0);
        return;
    }
    if (gUnk_03001BCC == 6) {
        gUnk_03000368.x08 = 0;
        gUnk_03000395 = 0;
        gUnk_030019A0 |= 0x20000000;
        gUnk_03001A1C |= 0x80;
        return;
    }
    sub_0804A8E8();
    if (gUnk_03000378 >= 0) {
        if (++gUnk_03000378 > 0x12B) {
            for (i = 0; i < gUnk_03001BC8; i++)
                gUnk_03001BB0[i]->x99 = 1;
            gUnk_03000378 = -1;
            gUnk_03001A1C &= ~0x4000000;
        } else {
            u16 blink = gUnk_03000378 & 4;

            for (i = 0; i < gUnk_03001BC8; i++) {
                if (gUnk_03001BB0[i]->x04 > 0x2C)
                    gUnk_03001BB0[i]->x99 = 1;
                else
                    gUnk_03001BB0[i]->x99 = blink;
            }
        }
    }
    if (gUnk_03001A60 == 0) {
        if (gUnk_03000395 != 0 && (((struct ActionList *)gUnk_030019AC->x84)->x0C & 0x4002)
            && ++gUnk_03000394 > 0)
            sub_0804EF38();
        if (--gUnk_03000368.x0B == 0) {
            gUnk_03000368.x09++;
            if (gUnk_03000368.x09 >= gUnk_03000368.x0A)
                gUnk_03000368.x09 = 0;
            gUnk_03000368.x0B = 0;
        }
    }
}
