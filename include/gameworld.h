#ifndef GAMEWORLD_H
#define GAMEWORLD_H

#include "player.h"

/* an animation entry (0x38 bytes) */
struct AnimEntry {
    u32 x00;
    u32 x04;
    struct OamData *x08;
    u32 x0C;
    u16 x10;
    u16 x12;
    u8 x14;
    u8 x15;
    u8 x16;
    u8 x17;
    u8 pad_18[0x18];
    u32 (*x30)(struct Player *);
    u32 (*x34)(struct Player *);
};

struct Desc {
    u8 pad_00[6];
    u16 x06;
};

/* a 0x28-byte slot of the world's table at +0x6C */
struct WorldSub {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 pad_03[5];
    u32 x08;
    struct Player *x0C;
    u8 x10;
    u8 x11;
    u8 x12;
    u8 x13;
    u8 pad_14[0xC];
    u32 x20;
    u8 pad_24[4];
};

/* *gUnk_030006E0 */
struct World {
    u8 pad_00[8];
    struct Player *x08;
    struct Player *x0C;
    u8 x10;
    u8 x11;
    u8 x12;
    u8 pad_13[5];
    s16 x18;
    u16 x1A;
    u8 pad_1C[4];
    s32 x20;
    u8 pad_24[0x14];
    u8 x38;
    u8 pad_39[7];
    u8 x40;
    u8 x41;
    u8 x42;
    u8 pad_43;
    struct Player *x44;
    struct Player *x48;
    struct Player *x4C;
    u8 x50;
    u8 x51;
    u8 x52;
    u8 pad_53[0x64 - 0x53];
    u32 x64;
    u8 x68;
    u8 pad_69[3];
    struct WorldSub subs[1];
};

extern struct World *gUnk_030006E0;

#endif
