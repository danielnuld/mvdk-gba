/* NONMATCHING: registers only - '(REG_WAITCNT & ~3)' puts the mask in r0 and the value in r1 (ROM: value r0, mask r1) */
#include "flash.h"

extern u16 (*gUnk_03001F34)(u8, u32, u8);

u32 sub_08074464(void)
{
    u16 buf[0x20];
    u32 r;

    REG_WAITCNT = (REG_WAITCNT & ~3) | gUnk_03001F3C->wait[0];
    FLASH_5555 = 0xAA;
    FLASH_2AAA = 0x55;
    FLASH_5555 = 0x80;
    FLASH_5555 = 0xAA;
    FLASH_2AAA = 0x55;
    FLASH_5555 = 0x10;
    sub_0807405C(buf);
    r = gUnk_03001F34(3, FLASH_BASE, 0xFF);
    REG_WAITCNT = (REG_WAITCNT & ~3) | 3;
    return r;
}
