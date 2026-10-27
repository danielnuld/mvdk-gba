/* NONMATCHING: t = a << 24 kept across calls and (t >> 24) for every (s8)a, as in the ROM (j in r6, t in sb, the final/EE4 uses recomputed from t). Left: base gets r7 (ROM r1: global.c records conflicts of base with r0-r5 here), so same/a/f shift registers, and the j == 6 tails cross-jump differently (ROM keeps 5 copies, its ldrsh scratch rotating r5/r4/r5/r6/r4), the ROM also spills &BC[j] (sub sp, #4) */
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
    s32 t;

    if ((s8)a == (s8)b && gUnk_03000082 == 2)
        same = 1;
    t = a << 24;
    if ((t >> 24) == 6) {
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
                    sub_08018D0C(gUnk_080792DC, base + 0x12, gUnk_080789BC[(t >> 24)].x, gUnk_080789BC[(t >> 24)].y);
                    sub_08018D0C(gUnk_080792F4, (t >> 24) + 0x12, gUnk_080789BC[(t >> 24)].x + 8, gUnk_080789BC[(t >> 24)].y);
                } else {
                    sub_08018D0C(gUnk_080792DC, base, gUnk_080789BC[(t >> 24)].x, gUnk_080789BC[(t >> 24)].y);
                    sub_08018D0C(gUnk_080792F4, (t >> 24), gUnk_080789BC[(t >> 24)].x + 8, gUnk_080789BC[(t >> 24)].y);
                }
            } else {
                if ((m & 0xC0) == 0xC0) {
                    sub_08018D0C(gUnk_080792DC, base + 0x18, gUnk_080789BC[(t >> 24)].x, gUnk_080789BC[(t >> 24)].y);
                    sub_08018D0C(gUnk_080792F4, (t >> 24) + 0x18, gUnk_080789BC[(t >> 24)].x + 8, gUnk_080789BC[(t >> 24)].y);
                } else {
                    sub_08018D0C(gUnk_080792DC, base, gUnk_080789BC[(t >> 24)].x, gUnk_080789BC[(t >> 24)].y);
                    sub_08018D0C(gUnk_080792F4, (t >> 24), gUnk_080789BC[(t >> 24)].x + 8, gUnk_080789BC[(t >> 24)].y);
                }
            }
        } else {
            if (same) {
                sub_08018D0C(gUnk_080792DC, base, gUnk_080789BC[(t >> 24)].x, gUnk_080789BC[(t >> 24)].y);
                sub_08018D0C(gUnk_080792F4, (t >> 24), gUnk_080789BC[(t >> 24)].x + 8, gUnk_080789BC[(t >> 24)].y);
            } else {
                sub_08018D0C(gUnk_080792DC, base + 6, gUnk_080789BC[(t >> 24)].x, gUnk_080789BC[(t >> 24)].y);
                sub_08018D0C(gUnk_080792F4, (t >> 24) + 6, gUnk_080789BC[(t >> 24)].x + 8, gUnk_080789BC[(t >> 24)].y);
            }
        }
        sub_08019234((t >> 24), same, m);
    }
}
