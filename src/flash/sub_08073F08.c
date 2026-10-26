/* NONMATCHING: matches byte-for-byte with CFLAGS -O1 (the SDK flash library is built -O1, Makefile uses -O2): build src/flash/ with -O1 and move it there */
#include "../lib2/flash.h"

extern u16 gUnk_03000882;
extern u8 gUnk_03001F2C;

void sub_08073F08(void)
{
    if (gUnk_03000882 != 0) {
        if (--gUnk_03000882 == 0)
            gUnk_03001F2C = 1;
    }
}
