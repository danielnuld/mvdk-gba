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


void sub_08019D0C(u8 a, u8 base, u8 b, u32 m_, u32 f_)
{
    u8 m;
    u8 f;
    u8 same;
    s8 b_;
    s32 t;

    do { b_ = base; } while (0);
    do { m = m_; } while (0);
    f = f_;

    {
        u8 t_ = 0;
        if ((s8)a == (s8)b && gUnk_03000082 == 2)
            t_ = 1;
        do { same = t_; } while (0);
    }
    {
        s32 j = (s8)a;
        t = a << 24;
        if (j == 6) {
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
                        sub_08018D0C(gUnk_080792DC, b_ + 0x12, gUnk_080789BC[(t >> 24)].x, gUnk_080789BC[(t >> 24)].y);
                        sub_08018D0C(gUnk_080792F4, (t >> 24) + 0x12, gUnk_080789BC[(t >> 24)].x + 8, gUnk_080789BC[(t >> 24)].y);
                    } else {
                        sub_08018D0C(gUnk_080792DC, b_, gUnk_080789BC[(t >> 24)].x, gUnk_080789BC[(t >> 24)].y);
                        sub_08018D0C(gUnk_080792F4, (u32)t >> 24, gUnk_080789BC[(t >> 24)].x + 8, gUnk_080789BC[(t >> 24)].y);
                    }
                } else {
                    if ((m & 0xC0) == 0xC0) {
                        sub_08018D0C(gUnk_080792DC, b_ + 0x18, gUnk_080789BC[(t >> 24)].x, gUnk_080789BC[(t >> 24)].y);
                        sub_08018D0C(gUnk_080792F4, (t >> 24) + 0x18, gUnk_080789BC[(t >> 24)].x + 8, gUnk_080789BC[(t >> 24)].y);
                    } else {
                        sub_08018D0C(gUnk_080792DC, b_, gUnk_080789BC[(t >> 24)].x, gUnk_080789BC[(t >> 24)].y);
                        sub_08018D0C(gUnk_080792F4, (u32)t >> 24, gUnk_080789BC[(t >> 24)].x + 8, gUnk_080789BC[(t >> 24)].y);
                    }
                }
            } else {
                if (same) {
                    sub_08018D0C(gUnk_080792DC, b_, gUnk_080789BC[(t >> 24)].x, gUnk_080789BC[(t >> 24)].y);
                    sub_08018D0C(gUnk_080792F4, (u32)t >> 24, gUnk_080789BC[(t >> 24)].x + 8, gUnk_080789BC[(t >> 24)].y);
                } else {
                    sub_08018D0C(gUnk_080792DC, b_ + 6, gUnk_080789BC[(t >> 24)].x, gUnk_080789BC[(t >> 24)].y);
                    sub_08018D0C(gUnk_080792F4, (t >> 24) + 6, gUnk_080789BC[(t >> 24)].x + 8, gUnk_080789BC[(t >> 24)].y);
                }
            }
            sub_08019234((t >> 24), same, m);
        }
    }
}
