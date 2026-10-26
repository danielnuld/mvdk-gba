/* NONMATCHING: matches byte-for-byte with CFLAGS -O1 (the SDK flash library is built -O1, Makefile uses -O2): build src/flash/ with -O1 and move it there */
#include "../lib2/flash.h"

extern u8 *gUnk_03001F4C;
extern u8 gUnk_03000880;
extern u16 gUnk_03000882;
extern u16 *gUnk_03000884;
extern u16 gUnk_03000888;
extern u8 gUnk_03001F2C;

void sub_08073F6C(u8 phase)
{
    u16 *p = (u16 *)(gUnk_03001F4C + phase * 6);
    u16 *reg;

    gUnk_03000888 = REG_IME;
    REG_IME = 0;
    reg = gUnk_03000884;
    reg[1] = 0;
    REG_IE |= 8 << gUnk_03000880;
    gUnk_03001F2C = 0;
    gUnk_03000882 = *p;
    p++;
    *reg = *p;
    gUnk_03000884 = reg + 1;
    reg[1] = p[1];
    gUnk_03000884 = reg;
    REG_IF = 8 << gUnk_03000880;
    REG_IME = 1;
}
