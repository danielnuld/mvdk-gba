/* NONMATCHING: matches byte-for-byte with CFLAGS -O1 (the SDK flash library is built -O1, Makefile uses -O2): build src/flash/ with -O1 and move it there */
#include "../lib2/flash.h"

u32 sub_0807418C(u16 sectorNum, u8 *src)
{
    u16 *funcSrc;
    u16 *funcDest;
    u16 i;
    u8 buf[0x100];
    u32 (*verify)(u8 *, u8 *, u32);

    REG_WAITCNT = (REG_WAITCNT & 0xFFFC) | 3;
    if (gUnk_03001F3C->romSize == 0x20000) {
        sub_08073E48(sectorNum >> 4);
        sectorNum &= 0xF;
    }
    funcSrc = (u16 *)sub_0807415C;
    funcSrc = (u16 *)((s32)funcSrc & ~1);
    funcDest = (u16 *)buf;
    i = ((s32)sub_0807418C - (s32)sub_0807415C) >> 1;
    while (i != 0) {
        *funcDest++ = *funcSrc++;
        i--;
    }
    verify = (u32 (*)(u8 *, u8 *, u32))((s32)buf + 1);
    return verify(src, (u8 *)(FLASH_BASE + (sectorNum << gUnk_03001F3C->shift)), gUnk_03001F3C->size);
}
