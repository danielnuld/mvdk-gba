#ifndef MUS_H
#define MUS_H

#include "global.h"

/* a track of the music player (0x4C bytes) */
struct Trk {
    u8 pad_00[0x14];
    u8 x14;
    u8 pad_15[3];
    u8 x18;
    u8 pad_19;
    u8 x1A;
    u8 pad_1B[5];
    s32 x20;
    s8 x24;
    u8 pad_25;
    s16 x26;
    s16 x28;
    s16 x2A;
    s8 x2C;
    s8 x2D;
    u8 x2E;
    u8 pad_2F[3];
    u16 x32;
    u8 pad_34[2];
    u8 x36;
    u8 x37;
    u8 x38;
    u8 x39;
    u8 x3A;
    u8 x3B;
    u8 *x3C;
    u32 pad_40;
    u8 x44;
    u8 x45;
    u8 pad_46[2];
    s16 x48;
    s16 x4A;
};


/* the song header the player points to */
struct Hdr {
    u8 pad_00[0x26];
    u16 x26;
    u8 pad_28[0xC];
    u16 x34;
    u16 x36;
    u16 x38;
    u16 x3A;
    u8 pad_3C[2];
    u16 x3E;
    u16 x40;
    u8 pad_42[2];
    u8 x44[0x200];
    u8 x244[0x40];
    struct { u32 x00; u32 x04; } x284[1];
};

/* the music player: 16 tracks at +4 */
struct Mus {
    struct Hdr *x00;
    struct Trk t[16];
    u32 a[8];
    u32 x4E4;
    s16 x4E8;
    s16 x4EA;
    s16 x4EC;
    u16 x4EE;
    s16 x4F0;
    s16 x4F2;
    s16 x4F4;
    s16 x4F6;
    s16 x4F8;
    u8 x4FA;
    u8 x4FB;
    u32 x4FC;
    s32 x500;
    s32 x504;
    s32 x508;
    s32 x50C;
    u8 x510[3];
};

extern s32 gUnk_03000824;
extern s32 gUnk_03000820;
extern struct { u8 x00; u8 x01; } *gUnk_03001F10;
extern struct Trk *gUnk_03001F28;
extern void (*gUnk_03001EFC)(struct Trk *, s32, s32, s32);

#endif
