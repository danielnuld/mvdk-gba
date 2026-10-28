/* NONMATCHING (diff 28 lines, was 52). Round 9: goto loops (no CSE of the loop asrs with the first test), u loaded
 * before t, t set in a two-level do { } while (0), and the table pointer p = gUnk_080B5424 copied after t (gives
 * push {r4, r5} and the adds r5, r0 copy). Left: i/u swapped (ROM i r3, u r4), the copy lands before the first
 * asrs (ROM after, so the asrs goes to r2, ours r0). r = t >> 24 as a statement before p = moves the copy but
 * shuffles every register (44-52). Tried: wrap levels on i/u/p/i++ sets, declaration orders.
 * Round 12: greedy insertion of empty asm ("r"/"+r" on i, u, t, p) at every statement: no gain; natural for loops (s8/s32 i) 94-102. */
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
    const u8 *p;

    if (gUnk_0300195C->x32 > 0) {
        i = 0;
        u = gUnk_080B5424[i];
        do { do { t = row << 24; } while (0); } while (0);
        p = gUnk_080B5424;
        if (u > (t >> 24)) {
            gUnk_03001B94 = u << 11;
            gUnk_03001A50 = 3;
            return;
        }
    l1:
        i++;
        if (i > 1)
            return;
        if ((v = *(const u8 *)((s32)i + (u32)p)) <= (t >> 24))
            goto l1;
    } else {
        i = 1;
        u = gUnk_080B5424[i];
        do { do { t = row << 24; } while (0); } while (0);
        p = gUnk_080B5424;
        if (u < (t >> 24)) {
            gUnk_03001B94 = u << 11;
            gUnk_03001A50 = 3;
            return;
        }
    l2:
        i--;
        if (i < 0)
            return;
        if ((v = *(const u8 *)((s32)i + (u32)p)) >= (t >> 24))
            goto l2;
    }
    gUnk_03001B94 = v << 11;
    gUnk_03001A50 = 3;
}
