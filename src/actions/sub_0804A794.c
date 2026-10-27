/* The ROM's hoisted-address registers come from the gcse hash order of the pool labels (bucket of "*.LCn" =
 * (44963 + n) mod ((insns/2)|1)). LCPAD makes a dead local holding a new symbol+offset constant: it takes the next
 * .LCn label (compiled, deleted as dead, never emitted) and so spaces the labels of the stored globals out. */
#include "player.h"

struct Unk03000368 {
    s32 x00;
    s32 x04;
    u8 x08;
    u8 x09;
    u8 x0A;
    u8 x0B;
};

struct Unk03000B90 {
    u8 pad_00[0x12];
    s16 x12;
};

extern u8 gUnk_03001B84;
extern u8 gUnk_0300038B;
extern s32 gUnk_030009C0;
extern u8 gUnk_03001B90;
extern struct Unk03000368 gUnk_03000368;
extern u32 gUnk_03001BB0[6];
extern u8 gUnk_03000380[6];
extern u8 gUnk_03001B8C;
extern u32 gUnk_03001A1C;
extern struct Unk03000B90 gUnk_03000B90;
extern u8 gUnk_080B53F4[][8];
extern u8 *gUnk_03000374;
extern u8 gUnk_03001BA0;
extern u8 gUnk_03001BCC;
extern u8 gUnk_03001BC8;
extern u8 gUnk_03000396;
extern u8 gUnk_03000387;
extern u8 gUnk_03000394;
extern u8 gUnk_03000395;
extern struct Player *gUnk_030019AC;
extern s16 gUnk_03000378;

/* resets the state around gUnk_030019AC (mode 2 and 5: gUnk_03001B90 = 0 and gUnk_03001A1C bit 0x2000); the
 * point at gUnk_03000368 starts 12 px (facing right) or 4 px ahead of it */
extern u8 gDummy1;
extern u8 gDummy2;
extern u8 gDummy3;
extern u8 gDummy4;
extern u8 gDummy5;
extern u8 gDummy6;
extern u8 gDummy7;
extern u8 gDummy8;
extern u8 gDummy9;
extern u8 gDummy10;
extern u8 gDummy11;
extern u8 gDummy12;
extern u8 gDummy13;
extern u8 gDummy14;
extern u8 gDummy15;
extern u8 gDummy16;
extern u8 gDummy17;
extern u8 gDummy18;
extern u8 gDummy19;
extern u8 gDummy20;
extern u8 gDummy21;
extern u8 gDummy22;
extern u8 gDummy23;
extern u8 gDummy24;
extern u8 gDummy25;
extern u8 gDummy26;
#define LCPAD(n) { u32 t_ = (u32)(&gUnk_03001B84 + (n)); }

void sub_0804A794(void)
{
    s16 i;

    for (i = 0; i <= 5; i++) {
        gUnk_03001BB0[i] = 0;
        gUnk_03000380[i] |= 0xFF;
    }
    LCPAD(1) LCPAD(2) LCPAD(3) LCPAD(4) LCPAD(5) LCPAD(6) LCPAD(7) LCPAD(8)
    gUnk_03001B84 = 0;
    LCPAD(9) LCPAD(10) LCPAD(11) LCPAD(12) LCPAD(13) LCPAD(14) LCPAD(15) LCPAD(16) LCPAD(17) LCPAD(18) LCPAD(19)
    gUnk_03001B8C = 0;
    LCPAD(20) LCPAD(21) LCPAD(22) LCPAD(23) LCPAD(24) LCPAD(25) LCPAD(26)
    gUnk_0300038B = 0;
    if (gUnk_030009C0 == 5 || gUnk_030009C0 == 2) {
        gUnk_03001B90 = 0;
        gUnk_03001A1C |= 0x2000;
    } else {
        gUnk_03001B90 = 1;
    }
    gUnk_03000374 = gUnk_080B53F4[gUnk_03000B90.x12];
    gUnk_03001BA0 = 0;
    gUnk_03001BCC = 0;
    gUnk_03001BC8 = 0;
    gUnk_03000396 = 0;
    gUnk_03000387 = 0;
    gUnk_03000394 = 0;
    gUnk_03000395 = 1;
    gUnk_03000368.x08 = 1;
    gUnk_03000368.x09 = 0;
    gUnk_03000368.x0A = 0;
    gUnk_03000368.x0B = 0;
    if (gUnk_030019AC->x40 == 0)
        gUnk_03000368.x00 = gUnk_030019AC->x + 0xC00;
    else
        gUnk_03000368.x00 = gUnk_030019AC->x + 0x400;
    gUnk_03000368.x04 = gUnk_030019AC->y;
    gUnk_03000378 = -1;
}
