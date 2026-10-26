/* NONMATCHING: natural rewrite (fields passed straight to the s16 parameters give the ldrsh forms, j==7 written with a call in every arm);
   left: the ROM computes the u8 id base + K as ((base << 24) + (K << 24)) >> 24, keeping per-arm stubs; ours adds then truncates */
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

void sub_080196CC(u8 a, u8 base, u8 b, u8 m, u8 f)
{
    u8 same = 0;
    s32 j;

    if (a == b && gUnk_03000082 == 0)
        same = 1;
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
