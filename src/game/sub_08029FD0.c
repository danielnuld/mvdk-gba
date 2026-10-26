#include "global.h"

extern u32 gUnk_03000124;
extern u16 gUnk_0300012A;
extern u16 gUnk_03000128;

u32 sub_08074348(void);
void sub_08073F30(u32, u32);
u32 sub_0802A0A8(void);

u32 sub_08029FD0(void)
{
    u32 v[2];
    u32 i;
    u32 flag;
    u32 best;
    u32 idx;

    if ((u16)sub_08074348() == 0) {
        gUnk_03000124 = 1;
        sub_08073F30(2, 0x08076D70);
        flag = 0;
        for (i = 0; i < 2; i++) {
            gUnk_0300012A = i;
            if (sub_0802A0A8()) {
                v[i] = gUnk_03000128;
                if (v[i] > 0xFFFC)
                    flag = 1;
            } else {
                v[i] = -1;
            }
        }
        if (flag) {
            for (i = 0; i < 2; i++) {
                if (v[i] <= 2)
                    v[i] += 0x10000;
            }
        }
        best = 0;
        idx = 0xFFFF;
        for (i = 0; i < 2; i++) {
            if (v[i] != -1 && v[i] >= best) {
                idx = i;
                best = v[i];
            }
        }
        gUnk_03000128 = best;
        gUnk_0300012A = idx;
    } else {
        gUnk_03000124 = 0;
    }
    return gUnk_03000124;
}
