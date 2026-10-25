#ifndef GBA_H
#define GBA_H

#include "global.h"

/* I/O registers (GBATEK "GBA I/O Map") */
#define REG_BLDCNT   (*(volatile u16 *)0x04000050)
#define REG_BLDALPHA (*(volatile u16 *)0x04000052)
#define REG_BLDY     (*(volatile u16 *)0x04000054)

#endif
