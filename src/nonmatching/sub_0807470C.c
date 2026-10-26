/* NONMATCHING: registers only - '(REG_WAITCNT & ~3)' puts the mask in r0 and the value in r1 (ROM: value r0, mask r1) */
#include "flash.h"

extern u16 (*gUnk_03001F34)(u8, u32, u8);

u32 sub_0807470C(u16 sector, u8 *src)
{
    u16 buf[0x20];
    u32 r;
    u8 *dst;

    if (sector >= gUnk_03001F3C->sectorCount)
        return 0x80FF;
    r = sub_080744D8(sector);
    if (r != 0)
        return r;
    sub_0807405C(buf);
    REG_WAITCNT = (REG_WAITCNT & ~3) | gUnk_03001F3C->wait[0];
    gUnk_03001F40 = gUnk_03001F3C->sectorSize;
    dst = (u8 *)(FLASH_BASE + (sector << gUnk_03001F3C->sectorShift));
    for (; gUnk_03001F40 != 0; gUnk_03001F40--, src++, dst++) {
        r = sub_08074574(src, dst);
        if (r != 0)
            break;
    }
    REG_WAITCNT = (REG_WAITCNT & ~3) | 3;
    return r;
}
