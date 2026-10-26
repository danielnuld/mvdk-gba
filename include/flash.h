#ifndef FLASH_H
#define FLASH_H

#include "global.h"

#define REG_WAITCNT (*(volatile u16 *)0x04000204)
#define FLASH_BASE 0x0E000000
#define FLASH_5555 (*(volatile u8 *)0x0E005555)
#define FLASH_2AAA (*(volatile u8 *)0x0E002AAA)

/* the chip descriptor the flash library keeps in gUnk_03001F3C */
struct FlashType {
    u32 romSize;
    u32 sectorSize;
    u8 sectorShift;
    u8 x9;
    u16 sectorCount;
    u16 xC;
    u16 xE;
    u16 wait[2];
    union {
        struct {
            u8 makerId;
            u8 deviceId;
        } separate;
        u16 joined;
    } ids;
};

/* what the table gUnk_08077FAC points to: five entry points, then the chip descriptor */
struct FlashSetup {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    struct FlashType type;
};

extern struct FlashType *gUnk_03001F3C;

extern u16 gUnk_03001F40;

void sub_0807405C(u16 *);
u16 sub_080744D8(u16);
u16 sub_08074574(u8 *, u8 *);

#endif
