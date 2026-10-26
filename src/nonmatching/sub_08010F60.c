/* NONMATCHING: register allocation / invariant hoisting differs (sibling of sub_08011098) */
#include "global.h"

struct Ctx {
    u8 b[0x37C];
};

extern struct Ctx *gUnk_08078900;
extern u8 gUnk_03000058;
extern u8 gUnk_03000B50;

void sub_0800F84C(s32 a);
void sub_08014D08(void);
void sub_0802A164(void);

void sub_08010F60(void)
{
    u8 *p = gUnk_08078900[gUnk_03000058].b;
    s16 i;
    s16 j;
    s32 k;

    p[0] = 5;
    *(u32 *)(p + 4) = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++) {
            p[(i * 8 + j) * 8 + 0x13] = 0xC0;
            p[(i * 8 + j) * 8 + 0x193] = 0xC0;
            p[(i * 8 + j) * 8 + 0x191] = 1;
            p[(i * 8 + j) * 8 + 0x192] = 1;
            p[(i * 8 + j) * 8 + 0x190] = 1;
            p[(i * 8 + j) * 8 + 0x11] = 1;
            p[(i * 8 + j) * 8 + 0x12] = 1;
            p[(i * 8 + j) * 8 + 0x10] = 1;
        }
        p[i * 8 + 0x323] = 0x80;
        p[i * 8 + 0x353] = 0x80;
        p[i * 8 + 0x321] = 1;
        p[i * 8 + 0x322] = 1;
        p[i * 8 + 0x320] = 1;
        p[i * 8 + 0x351] = 1;
        p[i * 8 + 0x352] = 1;
        p[i * 8 + 0x350] = 1;
        k = i * 8 + j;
        p[k * 8 + 0x13] = 0xC6;
        k++;
        p[k * 8 + 0x13] = 0xC6;
        p[(i * 8 + j) * 8 + 0x193] = 0xC6;
        p[0x313] = 0x80;
        p[0x31B] = 0x80;
    }
    sub_0800F84C(gUnk_03000058);
    sub_08014D08();
    if (gUnk_03000B50 == 1)
        sub_0802A164();
}
