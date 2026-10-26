#ifndef FLASH_H
#define FLASH_H

#include "global.h"

typedef volatile u8 vu8;
typedef volatile u16 vu16;

#define FLASH_BASE 0x0E000000
#define FLASH_WRITE(addr, data) (*(vu8 *)(FLASH_BASE + (addr)) = (data))
#define REG_IE (*(vu16 *)0x04000200)
#define REG_IF (*(vu16 *)0x04000202)
#define REG_WAITCNT (*(vu16 *)0x04000204)
#define REG_IME (*(vu16 *)0x04000208)

struct FlashType {
    u32 romSize;
    u16 size;
    u8 pad_06[2];
    u8 shift;
};

extern struct FlashType *gUnk_03001F3C;
extern u8 (*gUnk_03001F30)(u8 *);

void sub_08073E48(u8);
void sub_0807405C(u16 *);
u8 sub_08074058(u8 *);
void sub_0807409C(u8 *, u8 *, u32);
u8 *sub_0807415C(u8 *, u8 *, u32);
u32 sub_0807418C(u16, u8 *);

#endif
