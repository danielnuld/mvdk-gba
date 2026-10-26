/* NONMATCHING: the (s8)h==3 / ==1 tests in the H in {2,3}/{1} arms: ROM re-extends the ldrb result (lsls/asrs), we fold it to cmp; E-pointer register r3 instead of r2 */
#include "global.h"

struct Unk03000B90 {
    u8 pad[0x20];
    u32 x20;
};

extern u8 gUnk_0300010E;
extern u8 gUnk_0300010F;
extern u8 gUnk_0300010C;
extern u8 gUnk_0300010D;
extern s8 gUnk_03000BB4;
extern s8 gUnk_03000B80;
extern u8 gUnk_03000DF8;
extern s8 gUnk_03000DD0;
extern u8 gUnk_03000DF4;
extern struct Unk03000B90 gUnk_03000B90;

void sub_0802919C(u32 a, s32 b)
{
    struct Unk03000B90 *g;
    u32 t;
    u32 h;

    gUnk_0300010E = 0;
    if (gUnk_03000BB4 != 0) {
        gUnk_0300010C = 7;
        gUnk_03000DF8 = gUnk_0300010D = b;
        gUnk_03000DD0 = 0;
        if ((s8)b < 0)
            gUnk_0300010D = 0;
        gUnk_0300010D += 9;
        return;
    }
    t = gUnk_03000B90.x20 & 2;
    g = &gUnk_03000B90;
    if (t != 0) {
        gUnk_03000DD0 = a;
        if (gUnk_03000B80 == 0)
            gUnk_03000DF8 = 0xD;
        else
            gUnk_03000DF8 = 6;
        if (gUnk_03000DD0 == 5)
            gUnk_0300010F = 1;
        gUnk_03000DF4 = 7;
        gUnk_0300010C = gUnk_03000DD0;
        if (gUnk_03000B80 == 1)
            gUnk_0300010D = 0x19;
        else
            gUnk_0300010D = 0x16;
        return;
    }
    gUnk_03000DD0 = a;
    h = (u8)gUnk_03000B80;
    if ((u8)(h - 4) <= 1) {
        gUnk_0300010C = 8;
        gUnk_0300010D = 0x17;
    } else if ((u8)(h - 2) <= 1) {
        gUnk_03000DF8 = a;
        gUnk_03000DD0 = a;
        gUnk_0300010C = 6;
        gUnk_03000DF4 = a;
        if ((s8)h == 3)
            gUnk_03000DF4 = a + 6;
    } else if ((s8)h == 1) {
        gUnk_0300010E = 1;
        gUnk_03000DF8 = b;
        gUnk_03000DD0 = a;
        gUnk_0300010C = a;
        gUnk_03000DF4 = b;
    } else {
        gUnk_03000DF8 = b;
        if ((s8)b < 0)
            gUnk_03000DF8 = t;
        gUnk_03000DF4 = (s8)gUnk_03000DF8 >> 1;
        gUnk_0300010C = a;
    }
    gUnk_0300010D = gUnk_03000DF4 + 9;
    if (g->x20 & 1)
        gUnk_0300010D = 0x15;
}
