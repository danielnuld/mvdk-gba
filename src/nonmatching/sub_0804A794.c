/* NONMATCHING: only which symbol addresses go to callee-saved registers before the loop. The ROM hoists
 * gUnk_03001B84, gUnk_0300038B, gUnk_030009C0, gUnk_03001B90 and gUnk_03000368 (r8, sb, sl, ip, r3) and loads
 * gUnk_03001B8C at its store (stored 2nd: 1B84, 1B8C, 038B); ours hoists 1B8C instead of 9C0. A cast constant
 * address `*(u8 *)0x03001B8C = 0` stored second gives the ROM's hoisting with only r0/r2 swapped on two stores.
 * Cause: the hoisted loads are GCSE temps with equal global-alloc priority (2 refs, same live length), so the tie goes
 * to the lower pseudo number = gcse hash bucket order (raw hash of "*.LCn" = 44963 + n, table size (insns/2)|1, 51
 * here). With the ROM's store order (LC3 = 1B8C) only a 39-bucket table puts LC3 last; tried store orders, chained
 * stores, switch, a mode local, do/while, i < 6 (one of them gives 49 buckets, 47 is another).
 * agent6: an unused static inline above the function with k pooled constants shifts every .LCn by k (labels are
 * file-global, the helper is compiled but not emitted). With the ROM store order and k = 19, 1B8C becomes the
 * loser (loaded at its store, as in the ROM) but the high registers come out 1B84 sl / 038B r8 / 09C0 sb (ROM r8/sb/sl);
 * with consecutive labels no k gives buckets 1B84 < 038B < 09C0 < 1B8C. */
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
void sub_0804A794(void)
{
    s16 i;

    for (i = 0; i <= 5; i++) {
        gUnk_03001BB0[i] = 0;
        gUnk_03000380[i] |= 0xFF;
    }
    gUnk_03001B84 = 0;
    gUnk_0300038B = 0;
    gUnk_03001B8C = 0;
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
