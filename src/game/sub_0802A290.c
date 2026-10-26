#include "global.h"

extern u32 gUnk_03000124;
extern s32 gUnk_03000120;
extern s32 gUnk_03000118;
extern s32 gUnk_0300011C;
extern u16 (*gUnk_03001F38)(u16, s32);

u32 sub_0807418C(u16, s32);

u32 sub_0802A290(s32 a, s32 b, s32 c)
{
    u32 i;
    u32 ok;
    s32 r;

    if (gUnk_03000124 == 0)
        return 1;
    if (a >= 0) {
        gUnk_03000120 = a;
        gUnk_03000118 = b;
        gUnk_0300011C = c;
    }
    if (gUnk_0300011C <= 0)
        return 1;
    i = 0;
    do {
        r = gUnk_03001F38(gUnk_03000120, gUnk_03000118);
        switch (r) {
        case 0:
            if (sub_0807418C(gUnk_03000120, gUnk_03000118) == 0)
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
    if (ok == 0)
        return 0;
    gUnk_03000120++;
    gUnk_03000118 += 0x1000;
    gUnk_0300011C -= 0x1000;
    if (gUnk_0300011C > 0)
        return 0;
    return 1;
}
