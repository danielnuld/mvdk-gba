#include "global.h"

#define REG_WAITCNT (*(volatile u16 *)0x04000204)
#define FLASH_BASE 0x0E000000
#define FLASH_WRITE(addr, data) (*(volatile u8 *)(FLASH_BASE + (addr)) = (data))

struct FlashType2 {
    u32 romSize;
    u32 sectorSize;
    u8 sectorShift;
    u8 x9;
    u16 sectorCount;
    u16 xC;
    u16 xE;
    u16 wait[2];
};

extern const struct FlashType2 *gUnk_03001F3C;
extern u16 (*gUnk_03001F34)(u8, u8 *, u8);

void sub_0807405C(u16 *);

u16 sub_08074464(void)
{
    u16 result;
    u16 readFlash1Buffer[0x20];

    REG_WAITCNT = (REG_WAITCNT & ~3) | gUnk_03001F3C->wait[0];

    FLASH_WRITE(0x5555, 0xAA);
    FLASH_WRITE(0x2AAA, 0x55);
    FLASH_WRITE(0x5555, 0x80);
    FLASH_WRITE(0x5555, 0xAA);
    FLASH_WRITE(0x2AAA, 0x55);
    FLASH_WRITE(0x5555, 0x10);

    sub_0807405C(readFlash1Buffer);

    result = gUnk_03001F34(3, (u8 *)FLASH_BASE, 0xFF);

    REG_WAITCNT = (REG_WAITCNT & ~3) | 3;

    return result;
}
