#ifndef OBJ18_H
#define OBJ18_H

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
    void (*x30)(struct Player *);
    u8 pad_34[4];
};

struct Desc {
    u8 pad_00[6];
    u16 x06;
};

struct Act {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 pad_03[5];
    s32 x08;
    s32 x0C;
    u8 x10;
    u8 x11;
    u8 x12;
    u8 x13;
    u8 pad_14[0xC];
    u32 x20;
    u32 x24;
};

/* the type's state (0x030006E0 points at it) */
struct Boss {
    u16 x00;
    u8 pad_02[2];
    void *x04;
    struct Player *x08;
    u8 pad_0C[4];
    u8 x10;
    u8 x11;
    u8 x12;
    u8 x13;
    s16 x14;
    u16 x16;
    u16 x18;
    u16 x1A;
    s16 x1C;
    u8 pad_1E[2];
    s32 x20;
    s32 x24;
    s32 x28;
    u16 x2C;
    u16 x2E;
    u8 x30;
    u8 x31;
    u8 x32;
    u8 pad_33;
    u16 x34;
    u8 x36;
    u8 x37;
    u8 x38;
    u8 x39;
    u8 x3A;
    u8 pad_3B;
    u16 x3C;
    u8 x3E;
    u8 pad_3F[0x21];
    u32 x60;
    u8 pad_64[8];
    struct Act act[4];
};

extern struct Boss *gUnk_030006E0;
extern struct AnimEntry gUnk_086641E8[];
extern u8 gUnk_0300196C;
extern struct Player *gUnk_030019AC;

void sub_0804A748(void *list, struct Player *p, s16 a, u8 b, u8 c, void *e);

#endif
