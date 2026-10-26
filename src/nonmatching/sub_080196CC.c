/* NONMATCHING: logic draft of the 19D0C twin (==0 variant, table 0807897C, 7 case, ends in sub_08018F88); not register/layout matched */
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

#define AC gUnk_0807897C
#define SY(p) (*(s16 *)&(p).y)
#define SX(p) (*(s16 *)&(p).x)
#define SY6(arr) (((s16 *)arr)[j * 4 + 2])

#define TRIPLE(id1, id2, id3)                                                  \
    sub_08018D0C(gUnk_080792C4, id1, SX(AC[j]), SY(AC[j]));                    \
    sub_08018D0C(gUnk_080792C4, id2, AC[j].x + 6, SY(AC[j]));                  \
    sub_08018D0C(gUnk_080792C4, id3, AC[j].x + 0xc, SY(AC[j]));                \
    sub_08018F88(a, same, m);

void sub_080196CC(u8 a, u8 base, u8 b, u8 m, u8 f)
{
    u8 same = 0;
    s32 j;

    if ((a << 24) == (b << 24) && gUnk_03000082 == 0)
        same = 1;
    j = (s8)a;
    if (j == 6) {
        if (f != 0) {
            if (same) {
                if ((m & 0xC0) == 0xC0) {
                    sub_08018D0C(gUnk_0807930C, 3, AC[j].x + 1, SY6(AC));
                    sub_08018D0C(gUnk_080792C4, (m & 7) + 0x15, AC[j].x + 0x1a, AC[j].y + 0x1a);
                    sub_08018D0C(gUnk_080794D4, 0, SX(AC[j]), AC[j].y + 0x14);
                } else {
                    sub_08018D0C(gUnk_0807930C, 0, AC[j].x + 1, SY6(AC));
                    if ((m & 7) != 0) {
                        sub_08018D0C(gUnk_080792C4, m & 7, AC[j].x + 0x1a, AC[j].y + 0x1a);
                        sub_08018D0C(gUnk_080794D4, 0, SX(AC[j]), AC[j].y + 0x14);
                    }
                }
            } else {
                if ((m & 0xC0) == 0xC0) {
                    sub_08018D0C(gUnk_0807930C, 4, AC[j].x + 1, SY6(AC));
                    sub_08018D0C(gUnk_080792C4, (m & 7) + 0x1c, AC[j].x + 0x1a, AC[j].y + 0x1a);
                    sub_08018D0C(gUnk_080794D4, 1, SX(AC[j]), AC[j].y + 0x14);
                } else {
                    sub_08018D0C(gUnk_0807930C, 0, AC[j].x + 1, SY6(AC));
                    if ((m & 7) != 0) {
                        sub_08018D0C(gUnk_080792C4, m & 7, AC[j].x + 0x1a, AC[j].y + 0x1a);
                        sub_08018D0C(gUnk_080794D4, 1, SX(AC[j]), AC[j].y + 0x14);
                    }
                }
            }
        } else {
            if (same)
                sub_08018D0C(gUnk_0807930C, 0, AC[j].x + 1, SY6(AC));
            else
                sub_08018D0C(gUnk_0807930C, 1, AC[j].x + 1, SY6(AC));
        }
    } else if (j == 7) {
        if (f != 0) {
            if (same) {
                if ((m & 0xC0) == 0xC0) {
                    sub_08018D0C(gUnk_08079324, 3, AC[j].x + 2, SY6(AC));
                    return;
                }
            } else {
                if ((m & 0xC0) == 0xC0) {
                    sub_08018D0C(gUnk_08079324, 4, AC[j].x + 2, SY6(AC));
                    return;
                }
            }
        }
        sub_08018D0C(gUnk_08079324, 0, AC[j].x + 2, SY6(AC));
    } else {
        if (f != 0) {
            if (same) {
                if ((m & 0xC0) == 0xC0) {
                    TRIPLE(base + 0x16, 0x15, j + 0x16)
                } else {
                    TRIPLE(base + 1, 0, j + 1)
                }
            } else {
                if ((m & 0xC0) == 0xC0) {
                    TRIPLE(base + 0x1d, 0x1c, j + 0x1d)
                } else {
                    TRIPLE(base + 1, 0, j + 1)
                }
            }
        } else {
            if (same) {
                TRIPLE(base + 1, 0, j + 1)
            } else {
                TRIPLE(base + 8, 7, j + 8)
            }
        }
    }
}
