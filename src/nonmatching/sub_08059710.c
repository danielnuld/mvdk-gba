/* NONMATCHING: o/p/&gUnk_03000432 allocation now matches (r5/r7/r6); the two TAIL copies get cross-jumped into one (ROM keeps both: its final *p reload uses r2 then r0 as the ldrsh scratch), and the D!=0 path loads &gUnk_03000444 straight into p (ROM: r2 then a copy) */
#include "player.h"

#define D (*(s8 *)&o->x34)

extern u8 gUnk_08076FA0[];
extern u8 gUnk_03000432;
extern s16 gUnk_03000444;
extern u16 gUnk_0300042C;
extern u8 gUnk_03000434;
extern u8 gUnk_03000435;
extern u16 gUnk_0300043A;
extern u8 gUnk_03000438;
extern u16 gUnk_086613B8[];
extern s8 gUnk_03001C80;

void *memcpy(void *, const void *, u32);
void sub_08059658(void);

#define TAIL         else if (D != 0) {             if (gUnk_0300043A >= gUnk_086613B8[gUnk_03000438]) {                 gUnk_0300043A = 0;                 gUnk_03000438++;                 if (gUnk_03000438 > 4)                     gUnk_03000438 = 0;                 gUnk_03000432 ^= 1;                 gUnk_03000435 ^= 1;             } else {                 gUnk_0300043A = gUnk_0300043A - (D - 4);             }         }

void sub_08059710(struct Player *o)
{
    s16 *p;
    s16 *q;
    s32 s;
    u8 tbl[22];
    memcpy(tbl, gUnk_08076FA0, 22);
    if (tbl[o->x04] == 0)
        return;
    if (gUnk_03000432 != 0) {
        if (D == 0) {
            gUnk_03000444 = 0x1E0 + gUnk_03000444;
            p = &gUnk_03000444;
        } else {

            if (gUnk_0300042C != 0) {
                p = &gUnk_03000444;
                s = (4 - D) * 0xC0 + 0x180;
            } else {
                p = &gUnk_03000444;
                s = (4 - D) * 0x60 + 0xC0;
            }
            *p = s + *p;
        }
        if (*p > 0x4FFF) {
            if (gUnk_03000434 == 1)
                sub_08059658();
            *p = 0x5000;
            gUnk_03000432 ^= 1;
            gUnk_03000435 ^= 1;
        }
        TAIL
    } else {
        if (D == 0) {
            gUnk_03000444 = -0x1E0 + gUnk_03000444;
            p = &gUnk_03000444;
        } else {

            if (gUnk_0300042C != 0) {
                p = &gUnk_03000444;
                s = (4 - D) * 0xC0 + 0x180;
            } else {
                p = &gUnk_03000444;
                s = (4 - D) * 0x60 + 0xC0;
            }
            *p = *p - s;
        }
        if (*p <= -0x5000) {
            if (gUnk_03000434 == 1)
                sub_08059658();
            *p = -0x5000;
            gUnk_03000432 ^= 1;
            gUnk_03000435 ^= 1;
        }
        TAIL
    }
    o->x = o->x10 + *p;
    gUnk_03001C80 = -(*p >> 8);
}
