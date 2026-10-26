#include "global.h"

struct Frame {
    u8 x00;
    u8 dur;
    u8 pad_02[0x22];
};

struct Unk03000B90 {
    u8 pad_00[0x20];
    u32 x20;
};

extern u8 gUnk_03000BBC;
extern s8 gUnk_03000B74;
extern s8 gUnk_03000B80;
extern struct Unk03000B90 gUnk_03000B90;
extern u8 gUnk_03000B58;
extern u8 gUnk_03000A10[];
extern struct Frame gUnk_082F0364[];
extern struct Frame gUnk_08587E38[];
extern struct Frame gUnk_082EE214[];
extern struct Frame gUnk_082EF144[];
extern struct Frame gUnk_082EEEF4[];

s32 sub_0800FCE4(s32 a, s32 b, s32 c);

void sub_0800CC6C(void)
{
    u8 v = gUnk_03000BBC;
    s32 n = gUnk_03000B74;

    if (gUnk_03000B80 == 0) {
        n >>= 1;
        if (gUnk_03000B90.x20 & 2)
            n = 7;
    }
    if (sub_0800FCE4(gUnk_03000B80, (s8)gUnk_03000B58, n) != 0) {
        if (gUnk_03000A10[0x123] >= gUnk_082F0364[gUnk_03000A10[0x124]].dur) {
            gUnk_03000A10[0x123] = 0;
            gUnk_03000A10[0x124]++;
            if (gUnk_03000A10[0x124] > 5)
                gUnk_03000A10[0x124] = 0;
        } else {
            gUnk_03000A10[0x123]++;
        }
    }
    if (gUnk_03000A10[0x7B] != 0) {
        s32 w = (s8)v;

        gUnk_03000A10[0xD] = (w * 0x199A) >> 16;
        gUnk_03000A10[0xC] = w - gUnk_03000A10[0xD] * 10;
        if (gUnk_03000A10[0xC] > 9)
            gUnk_03000A10[0xC] = 9;
        gUnk_03000A10[0xD] = (w * 0x199A) >> 16;
        if (gUnk_03000A10[0x7D] < gUnk_08587E38[gUnk_03000A10[0x7C]].dur) {
            gUnk_03000A10[0x7D] += 2;
        } else {
            gUnk_03000A10[0x7C]++;
            gUnk_03000A10[0x7D] = 0;
            if (gUnk_03000A10[0x7C] > 0x1F) {
                gUnk_03000A10[0x7C] = 0;
                gUnk_03000A10[0x7B] = 0;
            }
        }
    }
    if (gUnk_03000A10[0x122] == 0) {
        if (gUnk_03000A10[0x120] == gUnk_082EE214[gUnk_03000A10[0x121]].dur) {
            if (gUnk_03000A10[0x121] == 0)
                gUnk_03000A10[0x121]++;
            else
                gUnk_03000A10[0x121] = 0;
            gUnk_03000A10[0x120] = 0;
        } else {
            gUnk_03000A10[0x120]++;
        }
    } else if (gUnk_03000A10[0x122] == 1) {
        if (gUnk_03000A10[0x120] == gUnk_082EF144[gUnk_03000A10[0x121]].dur) {
            if (gUnk_03000A10[0x121] == 0)
                gUnk_03000A10[0x121]++;
            else
                gUnk_03000A10[0x121] = 0;
            gUnk_03000A10[0x120] = 0;
        } else {
            gUnk_03000A10[0x120]++;
        }
    } else if (gUnk_03000A10[0x122] == 2) {
        if (gUnk_03000A10[0x120] == gUnk_082EEEF4[gUnk_03000A10[0x121]].dur) {
            if (gUnk_03000A10[0x121] == 0)
                gUnk_03000A10[0x121]++;
            else
                gUnk_03000A10[0x121] = 0;
            gUnk_03000A10[0x120] = 0;
        } else {
            gUnk_03000A10[0x120]++;
        }
    }
}
