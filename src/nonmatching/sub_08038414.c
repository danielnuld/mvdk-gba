/* NONMATCHING: logic matches; ROM hoists the pool loads in a different order and keeps a/b in ip/r7 (ours r8/ip) */
#include "global.h"

extern u32 gUnk_03001A1C;
extern s8 gUnk_030019D8;
extern u32 gUnk_030019A0;
extern u8 gUnk_03001944;
extern u8 gUnk_03001990;
extern u8 gUnk_030019F4;
extern u8 gUnk_03001A10[];
extern u8 gUnk_030019C0[];
extern u8 gUnk_03001A4C;
extern u8 gUnk_030019A4;
extern u16 gUnk_03001984;
extern u16 gUnk_03001A3C;

void sub_08038414(u16 a, u16 b)
{
    u32 v = gUnk_03001A1C;
    if ((v & 0x81100) != 0x80000 || gUnk_030019D8 == 5 || (v & 0x200000) != 0
        || (gUnk_030019A0 & 0x20000000) != 0) {
        s16 i;
        for (i = 0; i < 10; i++) {
            gUnk_030019C0[i] = 0;
            gUnk_03001A10[i] = 0;
        }
        gUnk_030019F4 = 0;
        gUnk_03001990 = 0;
        gUnk_03001944 = 0;
    } else {
        gUnk_03001A4C = gUnk_03001990;
        gUnk_03001A10[gUnk_03001944] = gUnk_03001990;
        gUnk_030019C0[gUnk_03001944] = gUnk_03001990 | gUnk_030019F4;
        if (gUnk_03001944 > 8)
            gUnk_03001944 = 0;
        else
            gUnk_03001944++;
        gUnk_030019F4 = gUnk_030019A4;
        gUnk_03001990 = gUnk_030019A4;
        if (a & 1)
            gUnk_03001990 = gUnk_030019A4 | 0x10;
        if (a & 2)
            gUnk_03001990 |= 0x20;
        if (b & 1)
            gUnk_030019F4 |= 0x10;
        if (b & 2)
            gUnk_030019F4 |= 0x20;
        if (b & 0xF0) {
            if (b & 0x40) {
                gUnk_03001990 |= 1;
                gUnk_030019F4 |= 1;
            }
            if (b & 0x80) {
                gUnk_03001990 |= 2;
                gUnk_030019F4 |= 2;
            }
            if (b & 0x20) {
                gUnk_03001990 |= 4;
                gUnk_030019F4 |= 4;
            }
            if (b & 0x10) {
                gUnk_03001990 |= 8;
                gUnk_030019F4 |= 8;
            }
        }
        if (gUnk_03001990 != 0)
            gUnk_03001984 = 0;
        else
            gUnk_03001984 = (gUnk_03001984 + 1) & 0x7FFF;
        if (gUnk_03001990 != gUnk_03001A4C)
            gUnk_03001A3C = 0;
        else
            gUnk_03001A3C = gUnk_03001A3C + 1;
    }
}
