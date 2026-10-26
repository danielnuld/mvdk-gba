#ifndef SND_H
#define SND_H

#include "global.h"

/* an 0x18-byte entry of the table at gUnk_03001E50.tbl (index gUnk_0300199C, 1-based) */
struct SndEnt {
    s32 x00;
    u16 x04;
    u8 pad_06[2];
    u8 x08;
    u8 pad_09;
    u16 x0A;
    u16 x0C;
    u8 x0E;
    u8 pad_0F;
    u8 x10;
    u8 pad_11[3];
    struct { u8 pad[8]; u32 x08; } *x14;
};

struct SndG {
    u32 ramp[33];
    u32 x84;
    u32 x88;
    struct SndEnt *tbl;
};

extern struct SndG gUnk_03001E50;
extern u8 gUnk_0300199C;

/* a sound effect definition (0x1C bytes, table gUnk_08B3A4E0) */
struct SndDef {
    s32 x00;
    u32 x04;
    s32 x08;
    u32 x0C;
    u16 x10;
    u8 x12;
    u8 pad_13;
    u32 x14;
    u32 x18;
};

/* a voice (0x14 bytes) */
struct SndV {
    u8 x00; /* bit0 active, bit1 used, bit2 pan flag, bits4-7 priority */
    u8 x01;
    u8 x02;
    u8 x03;
    u32 x04; /* handle */
    s32 x08;
    s32 x0C;
    struct SndDef *x10;
};

/* the mixer state at *gUnk_03001F10 */
struct SndM {
    u8 count; /* number of voices */
    u8 flags;
    u8 x02;
    u8 x03;
    u8 x04;
    u8 x05;
    u8 x06;
    u8 x07;
    u8 x08;
    u8 pad_09[3];
    u32 x0C;
    u8 pad_10[0xFB8];
    u8 player[0x514]; /* at +0xFC8: the engine proper */
    struct SndV v[1]; /* at +0x14DC */
};

extern struct SndM *gUnk_03001F10;

/* the argument block of the mixing routine at *gUnk_03001EE4 */
struct MixArg {
    u32 x00;
    u32 x04;
    u32 x08; /* position */
    u32 x0C;
    u32 x10; /* end */
    u32 x14; /* loop */
    u32 x18;
    u32 x1C; /* volume left */
    u32 x20; /* volume right */
};

extern void (*gUnk_03001EE4)(struct MixArg *);
extern u16 gUnk_08B3A0A8[];

#define PLAYER ((void *)((u8 *)gUnk_03001F10 + 0xFC8))

#define REG_DMA1CNT (*(volatile u32 *)0x040000C4)
#define REG_DMA2CNT (*(volatile u32 *)0x040000D0)

#endif
