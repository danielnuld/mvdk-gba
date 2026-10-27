/* NONMATCHING: 52 diff lines (was 64). Round 7: row as u8 plus a kept `t = row << 24` and `(t >> 24)` at each use gives
 * the ROM's lsls before the first compare; left: the loop's `asrs r0, r1, #24` is CSE'd with the first test's asrs
 * (ROM recomputes it in the loop), and the table base copy to r5 / first value in r4 (push {r4, r5}) are missing.
 * Tried: a while loop with the rotated test (108-120), the first test with (s8)row, t set in the loop, s32 r.
 * Earlier: control flow (first test written out with its own store, then a do-while: the ROM first-test exits keep
 * their own ldr/lsls copy). */
#include "player.h"

extern struct Player *gUnk_0300195C;
extern const u8 gUnk_080B5424[2];
extern s32 gUnk_03001B94;
extern u8 gUnk_03001A50;

void sub_0804AAB8(void)
{
    u8 row = gUnk_0300195C->y >> 11;
    s32 t;
    s8 i;
    u8 u, v;
    s8 r;

    if (gUnk_0300195C->x32 > 0) {
        i = 0;
        t = row << 24;
        if ((u = gUnk_080B5424[i]) > (t >> 24)) {
            gUnk_03001B94 = u << 11;
            gUnk_03001A50 = 3;
            return;
        }
        do {
            r = t >> 24;
            i++;
            if (i > 1)
                return;
        } while ((v = gUnk_080B5424[i]) <= r);
    } else {
        i = 1;
        t = row << 24;
        if ((u = gUnk_080B5424[i]) < (t >> 24)) {
            gUnk_03001B94 = u << 11;
            gUnk_03001A50 = 3;
            return;
        }
        do {
            r = t >> 24;
            i--;
            if (i < 0)
                return;
        } while ((v = gUnk_080B5424[i]) >= r);
    }
    gUnk_03001B94 = v << 11;
    gUnk_03001A50 = 3;
}
