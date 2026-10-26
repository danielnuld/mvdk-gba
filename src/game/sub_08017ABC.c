#include "global.h"

struct Tbl {
    u8 pad[0x108];
    void *hdr[1];
};

extern struct Tbl *gUnk_03000070;
extern u16 *gUnk_03000074;

void sub_0800667C(s32, s32, s32, s32, u16 *, s32, s32);
void sub_08006548(s32, s32, void *, u16 *, s32);

void sub_08017ABC(u32 unused, s8 n)
{
    s16 a;
    s16 b;

    n--;
    if (n < 0)
        n = 0;
    else if (n > 6)
        n = 6;
    a = n * 5;
    b = n * 3 + 7;
    sub_0800667C(0, 0, 0x20, 2, gUnk_03000074, 5, 0);
    sub_08006548(b, 0, gUnk_03000070->hdr[a], gUnk_03000074, 5);
    sub_08006548(0, 2, gUnk_03000070->hdr[a + 1], gUnk_03000074, 5);
    sub_08006548(0, 5, gUnk_03000070->hdr[a + 2], gUnk_03000074, 5);
    sub_08006548(0x1D, 5, gUnk_03000070->hdr[a + 3], gUnk_03000074, 5);
    sub_08006548(0, 0x11, gUnk_03000070->hdr[a + 4], gUnk_03000074, 5);
}
