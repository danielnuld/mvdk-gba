#include "global.h"

extern u32 gUnk_03000124;
extern u16 gUnk_0300012A;
extern u16 gUnk_03000128;
extern u8 gUnk_02032FF8[];
extern u16 (*gUnk_03001F38)(u16, u8 *);

u32 sub_0807418C(u16, u8 *);

u32 sub_0802A164(void)
{
    u32 i;
    u32 ok;
    s32 r;
    u16 sum;
    u16 j;
    u8 *p = gUnk_02032FF8;
    u8 *buf;
    u32 v;
    u16 w;

    if (gUnk_03000124 == 0)
        return 0;
    p[0] = 0x44;
    p[1] = 0x4B;
    if (gUnk_0300012A == 0xFFFF) {
        gUnk_03000128 = 0;
        gUnk_0300012A = 0;
    } else {
        gUnk_03000128++;
        gUnk_0300012A = (gUnk_0300012A + 1) % 2;
    }
    *(u8 *)0x02032FFA = 0;
    *(u8 *)0x02032FFB = 0x10;
    w = gUnk_03000128;
    *(u8 *)0x02032FFC = w;
    *(u8 *)0x02032FFD = w >> 8;
    sum = 0;
    buf = (u8 *)0x02032000;
    for (j = 0; j <= 0xFF7; j++)
        { v = buf[j] + 1; sum = sum + (v + j); }
    *(u8 *)0x02032FFE = sum;
    *(u8 *)0x02032FFF = (sum & 0xFF00) >> 8;
    i = 0;
    do {
        r = gUnk_03001F38(gUnk_0300012A, (u8 *)0x02032000);
        switch (r) {
        case 0:
            if (sub_0807418C(gUnk_0300012A, (u8 *)0x02032000) == 0)
                ok = 1;
            else
                ok = 0;
            break;
        case 0x80FF:
            ok = 0;
            continue;
        case 0x8004:
            ok = 0;
            continue;
        case 0xC001:
            ok = 0;
            continue;
        case 0xC002:
            ok = 0;
            continue;
        default:
            ok = 0;
            break;
        }
        if (ok)
            break;
    } while (i++ < 2);
    return ok;
}
