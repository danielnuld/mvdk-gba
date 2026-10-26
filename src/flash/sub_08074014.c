/* NONMATCHING: matches byte-for-byte with CFLAGS -O1 (the SDK flash library is built -O1, Makefile uses -O2): build src/flash/ with -O1 and move it there */
#include "../lib2/flash.h"

extern u8 gUnk_03000880;
extern u16 *gUnk_03000884;
extern u16 gUnk_03000888;

void sub_08074014(void)
{
    u16 *reg;

    REG_IME = 0;
    reg = gUnk_03000884;
    *reg = 0;
    reg++;
    gUnk_03000884 = reg;
    *reg = 0;
    reg--;
    gUnk_03000884 = reg;
    REG_IE &= ~(8 << gUnk_03000880);
    REG_IME = gUnk_03000888;
}
