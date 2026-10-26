/* NONMATCHING: registers only - '(REG_WAITCNT & ~3)' puts the mask in r0 and the value in r1 (ROM: value r0, mask r1) */
#include "flash.h"

u32 sub_080746D0(u8 *);
u32 sub_080746F4(u8 *, u32 (*)(u8 *));

u32 sub_080745AC(u16 sector, u8 *data)
{
    u16 buf[0x30];
    u8 *flash;
    u16 *s;
    u16 *d;
    u16 n;
    u8 i;
    u8 last;
    u16 r;

    if (sector > 0xF)
        return 0x80FF;
    flash = (u8 *)(FLASH_BASE + (sector << gUnk_03001F3C->sectorShift));
    s = (u16 *)sub_080746D0;
    s = (u16 *)((s32)s & ~1);
    d = buf;
    n = (u32)sub_080746F4 - (u32)sub_080746D0;
    while (n != 0) {
        *d++ = *s++;
        n -= 2;
    }
    i = 0;
    while (1) {
        r = sub_080744D8(sector);
        if (r == 0) {
            r = sub_080746F4(flash, (u32 (*)(u8 *))((u8 *)buf + 1));
            if (r == 0)
                break;
        }
        i++;
        if (i == 0x51)
            return r;
    }
    last = 1;
    if (i != 0)
        last = 6;
    for (i = 1; i <= last; i++)
        sub_080744D8(sector);
    sub_0807405C(buf);
    REG_WAITCNT = (REG_WAITCNT & ~3) | gUnk_03001F3C->wait[0];
    gUnk_03001F40 = gUnk_03001F3C->sectorSize;
    while (gUnk_03001F40 != 0) {
        r = sub_08074574(data, flash);
        if (r != 0)
            break;
        gUnk_03001F40--;
        data++;
        flash++;
    }
    REG_WAITCNT = (REG_WAITCNT & ~3) | 3;
    return r;
}
