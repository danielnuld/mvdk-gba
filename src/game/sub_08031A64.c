#include "global.h"

struct Unk08031A64 {
    u8 x00;
    u8 x01;
    u8 buf[5];
    u8 pad;
    s16 x08;
    s16 x0A;
};

extern u8 *gUnk_03000284;
void sub_0802FB18(void *, s32);

void sub_08031A64(s32 a, s32 x, s32 y)
{
    s32 i;
    s32 k;
    struct Unk08031A64 *e;

    if (a > 0) {
        for (i = 0; i < 6; i++) {
            e = (struct Unk08031A64 *)(gUnk_03000284 + i * 12);
            if (e->x00 == 0) {
                sub_0802FB18(e->buf, a);
                k = 5;
                if (e->pad == 0) {
                    while (--k > 0 && e->buf[k] == 0) {
                    }
                }
                e->x01 = k;
                e->x00 = 0x28;
                e->x08 = x + ((0x10 - (e->x01 + 1) * 6) >> 1);
                e->x0A = y;
                return;
            }
        }
    }
}
