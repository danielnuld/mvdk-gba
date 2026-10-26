/* NONMATCHING: matches byte-for-byte with CFLAGS -O1 (the SDK flash library is built -O1, Makefile uses -O2): build src/flash/ with -O1 and move it there */
#include "../lib2/flash.h"

void sub_0807405C(u16 *dest)
{
    u16 *src;
    u16 i;

    gUnk_03001F30 = (u8 (*)(u8 *))((s32)dest + 1);
    src = (u16 *)sub_08074058;
    src = (u16 *)((s32)src & ~1);
    i = ((s32)sub_0807405C - (s32)sub_08074058) >> 1;
    while (i != 0) {
        *dest++ = *src++;
        i--;
    }
}
