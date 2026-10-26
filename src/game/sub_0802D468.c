#include "global.h"

extern u8 gUnk_030001A0[];
extern u8 gUnk_08B32118[];
extern u8 gUnk_08B30F94[];
extern u8 gUnk_08B2FFDC[];
extern u8 gUnk_08B30768[];
extern u8 gUnk_08B2F5B8[];
extern u8 gUnk_08B2F070[];
extern u8 gUnk_08B35FC0[];
extern u8 gUnk_08B37168[];
extern u8 gUnk_08B3732C[];
extern u8 gUnk_08B37424[];

void sub_0802D468(u8 a, u8 b, u8 c, u8 d)
{
    gUnk_030001A0[4] = a;
    gUnk_030001A0[5] = b;
    gUnk_030001A0[6] = c;
    gUnk_030001A0[7] = d;
    switch (d) {
    case 0: *(u8 **)gUnk_030001A0 = gUnk_08B32118; break;
    case 1: *(u8 **)gUnk_030001A0 = gUnk_08B30F94; break;
    case 2: *(u8 **)gUnk_030001A0 = gUnk_08B2FFDC; break;
    case 4: *(u8 **)gUnk_030001A0 = gUnk_08B30768; break;
    case 5: *(u8 **)gUnk_030001A0 = gUnk_08B2F5B8; break;
    case 6: *(u8 **)gUnk_030001A0 = gUnk_08B2F070; break;
    case 7: *(u8 **)gUnk_030001A0 = gUnk_08B35FC0; break;
    case 3: *(u8 **)gUnk_030001A0 = gUnk_08B37168; break;
    case 8: *(u8 **)gUnk_030001A0 = gUnk_08B3732C; break;
    case 9: *(u8 **)gUnk_030001A0 = gUnk_08B37424; break;
    }
}
