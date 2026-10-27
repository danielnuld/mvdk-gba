/* NONMATCHING: control flow now matches (first test written out with its own store, then a do-while: the ROM first-test exits keep their own ldr/lsls copy). Left: registers and loop-invariant motion: the ROM keeps row<<24 in r1 and re-does asrs inside each loop (loop.c moved only the lsls), table base copied to r5 before the first cmp, first value in r4; here the loop.c hoists the whole s8 extension (the r = row copy in the loop only gets it to the loop entry) */
#include "player.h"

extern struct Player *gUnk_0300195C;
extern const u8 gUnk_080B5424[2];
extern s32 gUnk_03001B94;
extern u8 gUnk_03001A50;

void sub_0804AAB8(void)
{
    s8 row = gUnk_0300195C->y >> 11;
    s8 i;
    u8 u, v;
    s8 r;

    if (gUnk_0300195C->x32 > 0) {
        i = 0;
        if ((u = gUnk_080B5424[i]) > row) {
            gUnk_03001B94 = u << 11;
            gUnk_03001A50 = 3;
            return;
        }
        do {
            r = row;
            i++;
            if (i > 1)
                return;
        } while ((v = gUnk_080B5424[i]) <= r);
    } else {
        i = 1;
        if ((u = gUnk_080B5424[i]) < row) {
            gUnk_03001B94 = u << 11;
            gUnk_03001A50 = 3;
            return;
        }
        do {
            r = row;
            i--;
            if (i < 0)
                return;
        } while ((v = gUnk_080B5424[i]) >= r);
    }
    gUnk_03001B94 = v << 11;
    gUnk_03001A50 = 3;
}
