/* NONMATCHING: logic and call args right, but ROM spills &BC[a] to a stack slot in the 0x12/0x18/6 paths and keeps same/base in other registers; the y offsets (0x34 vs 0x30) and block order also differ */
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

#define BC gUnk_080789BC
#define AC gUnk_0807897C
#define SY(p) (*(s16 *)&(p).y)
#define SX(p) (*(s16 *)&(p).x)
#define SY6(arr) (((s16 *)arr)[j * 4 + 2])

#define SHARED                                                                  \
    sub_08018D0C(gUnk_080792DC, base, SX(BC[j]), SY(BC[j]));            \
    sub_08018D0C(gUnk_080792F4, (u8)a, BC[j].x + 8, SY(BC[j]));          \
    sub_08019234(a, same, m);

void sub_08019D0C(u8 a, u8 base, u8 b, u8 m, u8 f)
{
    u8 same = 0;
    s32 j;

    if ((a << 24) == (b << 24) && gUnk_03000082 == 2)
        same = 1;
    j = (s8)a;
    if (j == 6) {
        if (f != 0) {
            if (same) {
                if ((m & 0xC0) == 0xC0)
                    sub_08018D0C(gUnk_0807933C, 3, BC[j].x + 1, SY6(BC));
                else
                    sub_08018D0C(gUnk_0807933C, 0, BC[j].x + 1, SY6(AC));
            } else {
                if ((m & 0xC0) == 0xC0)
                    sub_08018D0C(gUnk_0807933C, 3, BC[j].x + 1, SY6(AC));
                else
                    sub_08018D0C(gUnk_0807933C, 0, BC[j].x + 1, SY6(AC));
            }
        } else {
            if (same)
                sub_08018D0C(gUnk_0807933C, 0, BC[j].x + 1, SY6(AC));
            else
                sub_08018D0C(gUnk_0807933C, 0, BC[j].x + 1, SY6(AC));
        }
    } else {
        if (f != 0) {
            if (same) {
                if ((m & 0xC0) == 0xC0) {
                    sub_08018D0C(gUnk_080792DC, base + 0x12, SX(BC[j]), SY(BC[j]));
                    sub_08018D0C(gUnk_080792F4, j + 0x12, BC[j].x + 8, SY(BC[j]));
                    sub_08019234(a, same, m);
                } else {
                    SHARED
                }
            } else {
                if ((m & 0xC0) == 0xC0) {
                    sub_08018D0C(gUnk_080792DC, base + 0x18, SX(BC[j]), SY(BC[j]));
                    sub_08018D0C(gUnk_080792F4, j + 0x18, BC[j].x + 8, SY(BC[j]));
                    sub_08019234(a, same, m);
                } else {
                    SHARED
                }
            }
        } else {
            if (same) {
                SHARED
            } else {
                sub_08018D0C(gUnk_080792DC, base + 6, SX(BC[j]), SY(BC[j]));
                sub_08018D0C(gUnk_080792F4, j + 6, BC[j].x + 8, SY(BC[j]));
                sub_08019234(a, same, m);
            }
        }
    }
}
