/* NONMATCHING: matches byte-for-byte with CFLAGS -O1 (the SDK flash library is built -O1, Makefile uses -O2): build src/flash/ with -O1 and move it there */
#include "../lib2/flash.h"

u16 sub_08073E6C(void)
{
    u16 flashId;
    u16 buf[0x20];
    u8 (*readFlash1)(u8 *);
    vu16 i;

    sub_0807405C(buf);
    readFlash1 = (u8 (*)(u8 *))((s32)buf + 1);
    FLASH_WRITE(0x5555, 0xAA);
    FLASH_WRITE(0x2AAA, 0x55);
    FLASH_WRITE(0x5555, 0x90);
    for (i = 20000; i != 0; i--)
        ;
    flashId = readFlash1((u8 *)(FLASH_BASE + 1)) << 8;
    flashId |= readFlash1((u8 *)FLASH_BASE);
    FLASH_WRITE(0x5555, 0xAA);
    FLASH_WRITE(0x2AAA, 0x55);
    FLASH_WRITE(0x5555, 0xF0);
    FLASH_WRITE(0x5555, 0xF0);
    for (i = 20000; i != 0; i--)
        ;
    return flashId;
}
