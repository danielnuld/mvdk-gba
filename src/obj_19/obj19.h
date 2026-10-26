#include "player.h"

struct Gfx {
    struct Player *x00;
    u32 x04;
    struct Player *x08;
    struct Player *x0C;
    u8 x10;
    u8 x11;
    u8 x12;
    u8 x13;
    u8 pad_14[4];
    u8 x18;
    u8 pad_19[0x38];
    u8 x51;
    u8 x52;
    u8 pad_53[0xB5];
    s16 x108;
    s16 x10A;
    s16 x10C;
    s16 x10E;
    u8 x110[3];
    u8 x113;
    u8 pad_114[0xC];
    s32 x120[12];
    s32 x150[12];
    s32 x180;
    s32 x184;
    s32 x188;
    s32 x18C;
    u32 x190;
    u32 x194;
    u32 x198;
    u32 x19C;
    u32 x1A0;
    u32 x1A4;
    u32 x1A8;
    u8 x1AC;
    u8 x1AD;
};

extern struct Gfx *gUnk_030006E4;
extern u8 gUnk_086660E0[];
extern u8 gUnk_08668D38[];

u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);
void sub_0804A748(void *a, struct Player *o, u32 id, u32 b, u32 c, void *tbl);
