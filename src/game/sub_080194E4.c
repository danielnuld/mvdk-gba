#include "global.h"

struct Pos {
    s32 x;
    s32 y;
};

extern struct Pos gUnk_0807897C[];
extern s8 gUnk_03000082;
extern const u8 gUnk_08079354[];
extern const u8 gUnk_0807936C[];

void sub_08018E38(const u8 *t, s16 x, s16 y);
void sub_08018EE0(const u8 *t, s16 x, s16 y);

void sub_080194E4(u8 a, u32 unused, u8 b, u8 m, u8 flag)
{
    u8 same = 0;
    s32 v;

    if ((a << 24) == (b << 24) && gUnk_03000082 == 0)
        same = 1;
    v = (s8)a;
    if (v == 6) {
        if (flag == 0)
            return;
        if (same) {
            if ((m & 0xC0) == 0xC0)
                sub_08018E38(gUnk_08079354, gUnk_0807897C[6].x + 0x22, gUnk_0807897C[6].y - 8);
        } else {
            if ((m & 0xC0) == 0xC0)
                sub_08018EE0(gUnk_0807936C, gUnk_0807897C[6].x + 0x22, gUnk_0807897C[6].y - 8);
        }
    } else if (v == 7) {
        if (flag == 0)
            return;
        if (same) {
            if ((m & 0xC0) == 0xC0)
                sub_08018E38(gUnk_08079354, gUnk_0807897C[7].x + 0x22, gUnk_0807897C[7].y - 8);
        } else {
            if ((m & 0xC0) == 0xC0)
                sub_08018EE0(gUnk_0807936C, gUnk_0807897C[7].x + 0x22, gUnk_0807897C[7].y - 8);
        }
    } else {
        if (flag == 0)
            return;
        if (same) {
            if ((m & 0xC0) == 0xC0)
                sub_08018E38(gUnk_08079354, gUnk_0807897C[v].x + 0x22, gUnk_0807897C[v].y - 8);
        } else {
            if ((m & 0xC0) == 0xC0)
                sub_08018EE0(gUnk_0807936C, gUnk_0807897C[v].x + 0x22, gUnk_0807897C[v].y - 8);
        }
    }
}
