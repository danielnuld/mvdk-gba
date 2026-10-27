/* NONMATCHING: only two insns swapped at entry: ROM movs r3,#0; lsrs r5,r0,#24 (a); lsls r2,r2,#24 (b); ours emits the lsls of b before the lsrs of a. Round 7: s8 base gives the ((base<<24)+(K<<24))>>24 stubs; same computed through a block temp (u8 t = 0; if (...) t = 1; same = t;) gives r3 then sb; b declared u32 and compared as (u8)b. Tried: b u16/s8/s32, a u32/s8 with (u8)a, (u8)b == a (swaps the cmp), u8 aa/bb locals, an inline isSame */
#include "global.h"

struct Pos {
    s32 x;
    s32 y;
};

extern struct Pos gUnk_0807897C[];
extern s8 gUnk_03000082;
extern const u8 gUnk_0807930C[];
extern const u8 gUnk_080792C4[];
extern const u8 gUnk_080794D4[];
extern const u8 gUnk_08079324[];

void sub_08018D0C(const u8 *t, u8 id, s16 x, s16 y);
void sub_08018F88(s8 a, u8 flag, u8 mask);

void sub_080196CC(u8 a, s8 base, u32 b, u8 m, u8 f)
{
    u8 same;
    s32 j;

    {
        u8 t = 0;
        if (a == (u8)b && gUnk_03000082 == 0)
            t = 1;
        same = t;
    }
    j = (s8)a;
    if (j == 6) {
        if (f != 0) {
            if (same) {
                if ((m & 0xC0) == 0xC0) {
                    sub_08018D0C(gUnk_0807930C, 3, gUnk_0807897C[j].x + 1, gUnk_0807897C[j].y);
                    sub_08018D0C(gUnk_080792C4, (m & 7) + 0x15, gUnk_0807897C[j].x + 0x1A, gUnk_0807897C[j].y + 0x1A);
                    sub_08018D0C(gUnk_080794D4, 0, gUnk_0807897C[j].x, gUnk_0807897C[j].y + 0x14);
                } else {
                    sub_08018D0C(gUnk_0807930C, 0, gUnk_0807897C[j].x + 1, gUnk_0807897C[j].y);
                    if ((m & 7) != 0) {
                        sub_08018D0C(gUnk_080792C4, m & 7, gUnk_0807897C[j].x + 0x1A, gUnk_0807897C[j].y + 0x1A);
                        sub_08018D0C(gUnk_080794D4, 0, gUnk_0807897C[j].x, gUnk_0807897C[j].y + 0x14);
                    }
                }
            } else {
                if ((m & 0xC0) == 0xC0) {
                    sub_08018D0C(gUnk_0807930C, 4, gUnk_0807897C[j].x + 1, gUnk_0807897C[j].y);
                    sub_08018D0C(gUnk_080792C4, (m & 7) + 0x1C, gUnk_0807897C[j].x + 0x1A, gUnk_0807897C[j].y + 0x1A);
                    sub_08018D0C(gUnk_080794D4, 1, gUnk_0807897C[j].x, gUnk_0807897C[j].y + 0x14);
                } else {
                    sub_08018D0C(gUnk_0807930C, 0, gUnk_0807897C[j].x + 1, gUnk_0807897C[j].y);
                    if ((m & 7) != 0) {
                        sub_08018D0C(gUnk_080792C4, m & 7, gUnk_0807897C[j].x + 0x1A, gUnk_0807897C[j].y + 0x1A);
                        sub_08018D0C(gUnk_080794D4, 1, gUnk_0807897C[j].x, gUnk_0807897C[j].y + 0x14);
                    }
                }
            }
        } else if (same) {
            sub_08018D0C(gUnk_0807930C, 0, gUnk_0807897C[j].x + 1, gUnk_0807897C[j].y);
        } else {
            sub_08018D0C(gUnk_0807930C, 1, gUnk_0807897C[j].x + 1, gUnk_0807897C[j].y);
        }
    } else if (j == 7) {
        if (f != 0) {
            if (same) {
                if ((m & 0xC0) == 0xC0)
                    sub_08018D0C(gUnk_08079324, 3, gUnk_0807897C[j].x + 2, gUnk_0807897C[j].y);
                else
                    sub_08018D0C(gUnk_08079324, 0, gUnk_0807897C[j].x + 2, gUnk_0807897C[j].y);
            } else {
                if ((m & 0xC0) == 0xC0)
                    sub_08018D0C(gUnk_08079324, 4, gUnk_0807897C[j].x + 2, gUnk_0807897C[j].y);
                else
                    sub_08018D0C(gUnk_08079324, 0, gUnk_0807897C[j].x + 2, gUnk_0807897C[j].y);
            }
        } else if (same) {
            sub_08018D0C(gUnk_08079324, 0, gUnk_0807897C[j].x + 2, gUnk_0807897C[j].y);
        } else {
            sub_08018D0C(gUnk_08079324, 0, gUnk_0807897C[j].x + 2, gUnk_0807897C[j].y);
        }
    } else {
        if (f != 0) {
            if (same) {
                if ((m & 0xC0) == 0xC0) {
                    sub_08018D0C(gUnk_080792C4, base + 0x16, gUnk_0807897C[j].x, gUnk_0807897C[j].y);
                    sub_08018D0C(gUnk_080792C4, 0x15, gUnk_0807897C[j].x + 6, gUnk_0807897C[j].y);
                    sub_08018D0C(gUnk_080792C4, j + 0x16, gUnk_0807897C[j].x + 0xC, gUnk_0807897C[j].y);
                } else {
                    sub_08018D0C(gUnk_080792C4, base + 1, gUnk_0807897C[j].x, gUnk_0807897C[j].y);
                    sub_08018D0C(gUnk_080792C4, 0, gUnk_0807897C[j].x + 6, gUnk_0807897C[j].y);
                    sub_08018D0C(gUnk_080792C4, j + 1, gUnk_0807897C[j].x + 0xC, gUnk_0807897C[j].y);
                }
            } else {
                if ((m & 0xC0) == 0xC0) {
                    sub_08018D0C(gUnk_080792C4, base + 0x1D, gUnk_0807897C[j].x, gUnk_0807897C[j].y);
                    sub_08018D0C(gUnk_080792C4, 0x1C, gUnk_0807897C[j].x + 6, gUnk_0807897C[j].y);
                    sub_08018D0C(gUnk_080792C4, j + 0x1D, gUnk_0807897C[j].x + 0xC, gUnk_0807897C[j].y);
                } else {
                    sub_08018D0C(gUnk_080792C4, base + 1, gUnk_0807897C[j].x, gUnk_0807897C[j].y);
                    sub_08018D0C(gUnk_080792C4, 0, gUnk_0807897C[j].x + 6, gUnk_0807897C[j].y);
                    sub_08018D0C(gUnk_080792C4, j + 1, gUnk_0807897C[j].x + 0xC, gUnk_0807897C[j].y);
                }
            }
        } else if (same) {
            sub_08018D0C(gUnk_080792C4, base + 1, gUnk_0807897C[j].x, gUnk_0807897C[j].y);
            sub_08018D0C(gUnk_080792C4, 0, gUnk_0807897C[j].x + 6, gUnk_0807897C[j].y);
            sub_08018D0C(gUnk_080792C4, j + 1, gUnk_0807897C[j].x + 0xC, gUnk_0807897C[j].y);
        } else {
            sub_08018D0C(gUnk_080792C4, base + 8, gUnk_0807897C[j].x, gUnk_0807897C[j].y);
            sub_08018D0C(gUnk_080792C4, 7, gUnk_0807897C[j].x + 6, gUnk_0807897C[j].y);
            sub_08018D0C(gUnk_080792C4, j + 8, gUnk_0807897C[j].x + 0xC, gUnk_0807897C[j].y);
        }
        sub_08018F88(a, same, m);
    }
}
