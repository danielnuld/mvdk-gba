/* NONMATCHING: same loop shape (first test on t[0], then i++ / bound / t[i] test), but the ROM keeps the first-test value in r4 and the table in r5 (push {r4, r5}) and gives the first-test exit its own copy of the store (ldr =gUnk_03001B94; lsls v; b store) while the loop exits share one; here both exits share one store and only r4 is used. The ROM also re-sign-extends row (asrs r0, r1, #24) inside each loop. */
#include "player.h"

extern struct Player *gUnk_0300195C;
extern const u8 gUnk_080B5424[2];
extern s32 gUnk_03001B94;
extern u8 gUnk_03001A50;

void sub_0804AAB8(void)
{
    s8 row = gUnk_0300195C->y >> 11;
    s8 i;
    u8 v;

    if (gUnk_0300195C->x32 > 0) {
        i = 0;
        while ((v = gUnk_080B5424[i]) <= row) {
            i++;
            if (i > 1)
                return;
        }
    } else {
        i = 1;
        while ((v = gUnk_080B5424[i]) >= row) {
            i--;
            if (i < 0)
                return;
        }
    }
    gUnk_03001B94 = v << 11;
    gUnk_03001A50 = 3;
}
