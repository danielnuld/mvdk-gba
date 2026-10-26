/* NONMATCHING: rewritten as plain nested ifs (closer than the macro draft). Remaining: j == 6 tails cross-jump differently (ROM shares the y load), same/j/base land in other registers (ROM: same in r7 via a copy, base stays in r1), and the 0x12/0x18/6 paths in ROM spill &BC[j] to a stack slot (sub sp, #4) */
#include "global.h"

struct Pos {
    s32 x;
    s32 y;
};

extern struct Pos gUnk_080789BC[];
extern struct Pos gUnk_0807897C[];
extern s8 gUnk_03000082;
extern const u8 gUnk_0807933C[];
extern const u8 gUnk_080792DC[];
extern const u8 gUnk_080792F4[];

void sub_08018D0C(const u8 *t, u8 id, s16 x, s16 y);
void sub_08019234(s8 a, u8 flag, u8 mask);

void sub_08019D0C(u8 a, u8 base, u8 b, u8 m, u8 f)
{
    u8 same = 0;

    if ((s8)a == (s8)b && gUnk_03000082 == 2)
        same = 1;
    if ((s8)a == 6) {
        if (f) {
            if (same) {
                if ((m & 0xC0) == 0xC0)
                    sub_08018D0C(gUnk_0807933C, 3, gUnk_080789BC[6].x + 1, gUnk_080789BC[6].y);
                else
                    sub_08018D0C(gUnk_0807933C, 0, gUnk_080789BC[6].x + 1, gUnk_0807897C[6].y);
            } else {
                if ((m & 0xC0) == 0xC0)
                    sub_08018D0C(gUnk_0807933C, 3, gUnk_080789BC[6].x + 1, gUnk_0807897C[6].y);
                else
                    sub_08018D0C(gUnk_0807933C, 0, gUnk_080789BC[6].x + 1, gUnk_0807897C[6].y);
            }
        } else {
            if (same)
                sub_08018D0C(gUnk_0807933C, 0, gUnk_080789BC[6].x + 1, gUnk_0807897C[6].y);
            else
                sub_08018D0C(gUnk_0807933C, 0, gUnk_080789BC[6].x + 1, gUnk_0807897C[6].y);
        }
    } else {
        if (f) {
            if (same) {
                if ((m & 0xC0) == 0xC0) {
                    sub_08018D0C(gUnk_080792DC, base + 0x12, gUnk_080789BC[(s8)a].x, gUnk_080789BC[(s8)a].y);
                    sub_08018D0C(gUnk_080792F4, (s8)a + 0x12, gUnk_080789BC[(s8)a].x + 8, gUnk_080789BC[(s8)a].y);
                } else {
                    sub_08018D0C(gUnk_080792DC, base, gUnk_080789BC[(s8)a].x, gUnk_080789BC[(s8)a].y);
                    sub_08018D0C(gUnk_080792F4, a, gUnk_080789BC[(s8)a].x + 8, gUnk_080789BC[(s8)a].y);
                }
            } else {
                if ((m & 0xC0) == 0xC0) {
                    sub_08018D0C(gUnk_080792DC, base + 0x18, gUnk_080789BC[(s8)a].x, gUnk_080789BC[(s8)a].y);
                    sub_08018D0C(gUnk_080792F4, (s8)a + 0x18, gUnk_080789BC[(s8)a].x + 8, gUnk_080789BC[(s8)a].y);
                } else {
                    sub_08018D0C(gUnk_080792DC, base, gUnk_080789BC[(s8)a].x, gUnk_080789BC[(s8)a].y);
                    sub_08018D0C(gUnk_080792F4, a, gUnk_080789BC[(s8)a].x + 8, gUnk_080789BC[(s8)a].y);
                }
            }
        } else {
            if (same) {
                sub_08018D0C(gUnk_080792DC, base, gUnk_080789BC[(s8)a].x, gUnk_080789BC[(s8)a].y);
                sub_08018D0C(gUnk_080792F4, a, gUnk_080789BC[(s8)a].x + 8, gUnk_080789BC[(s8)a].y);
            } else {
                sub_08018D0C(gUnk_080792DC, base + 6, gUnk_080789BC[(s8)a].x, gUnk_080789BC[(s8)a].y);
                sub_08018D0C(gUnk_080792F4, (s8)a + 6, gUnk_080789BC[(s8)a].x + 8, gUnk_080789BC[(s8)a].y);
            }
        }
        sub_08019234(a, same, m);
    }
}
