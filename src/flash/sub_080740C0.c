/* NONMATCHING: matches byte-for-byte with CFLAGS -O1 (the SDK flash library is built -O1, Makefile uses -O2): build src/flash/ with -O1 and move it there */
#include "../lib2/flash.h"

void sub_080740C0(u16 sectorNum, u32 offset, u8 *dest, u32 size)
{
    u8 *src;
    u16 *funcSrc;
    u16 *funcDest;
    u16 i;
    u16 buf[0x40];
    void (*readFlash)(u8 *, u8 *, u32);

    REG_WAITCNT = (REG_WAITCNT & 0xFFFC) | 3;
    if (gUnk_03001F3C->romSize == 0x20000) {
        sub_08073E48(sectorNum >> 4);
        sectorNum &= 0xF;
    }
    funcSrc = (u16 *)sub_0807409C;
    funcSrc = (u16 *)((s32)funcSrc & ~1);
    funcDest = buf;
    i = ((s32)sub_080740C0 - (s32)sub_0807409C) >> 1;
    while (i != 0) {
        *funcDest++ = *funcSrc++;
        i--;
    }
    readFlash = (void (*)(u8 *, u8 *, u32))((s32)buf + 1);
    src = (u8 *)(FLASH_BASE + (sectorNum << gUnk_03001F3C->shift) + offset);
    readFlash(src, dest, size);
}
