/* NONMATCHING: the ROM reloads the s32 entry for the second polynomial (ours CSEs it), uses a hoisted base in r8 and different register assignment */
#include "global.h"

struct Cnt {
    u8 pad[0x34];
    s8 x34;
};

extern struct Cnt *gUnk_030019AC;
extern u8 gUnk_03000A10[];
extern s32 gUnk_03000B6C;
extern u32 gUnk_03001A1C;
extern u16 gUnk_03000A9E[];

void sub_08008DA0(void)
{
    u8 i;
    s32 k;
    s32 *e;
    u16 *o;
    s32 t, u;

    k = 0x60;
    for (i = 0; i < gUnk_030019AC->x34; i++) {
        e = (s32 *)(gUnk_03000A10 + 0x9C) + i;
        t = *e;
        if (t <= 0x100) {
            o = (u16 *)(gUnk_03000A10 + 0x82) + i;
            u = 0x100 - t;
            *o = (u * u * k + t * (u * 2) * 0x97 + t * t * 0x97) >> 16;
            u = 0x100 - *e;
            gUnk_03000A9E[i] = (((u * u) + *e * (u * 2)) * 16 + *e * *e) >> 16;
            *e += 3;
            if (*e > 0x100) {
                if (i == 5)
                    gUnk_03000B6C += 0x1388;
                else
                    gUnk_03000B6C += 1000;
                if (i == gUnk_030019AC->x34 - 1)
                    gUnk_03001A1C |= 0x4300;
            }
        }
        k -= 13;
    }
}
