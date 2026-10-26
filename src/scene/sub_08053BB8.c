#include "player.h"

/* a layer/sprite description passed to sub_08055FB8 (0x50 bytes) */
struct SceneLayer {
    const void *x00;
    const void *x04;
    const void *x08;
    u16 x0C;
    u8 pad0E[2];
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    u8 pad28[0xC];
    u16 x34;
    u16 x36;
    u8 x38;
    u8 pad39;
    u16 x3A;
    u32 x3C;
    u16 x40;
    u16 x42;
    u16 x44;
    u8 pad46[2];
    u32 x48;
    u32 x4C;
};

extern const u8 gUnk_082EB2B0[];
extern const u8 gUnk_082EB2B8[];
extern const u8 gUnk_082EB244[];
extern const u8 gUnk_080C83A8[];
extern const u8 gUnk_080C83B0[];
extern const u8 gUnk_080C833C[];

void sub_08055B2C(u32, u32, u32, u32, struct SceneLayer *);

void sub_08053BB8(u32 a, u32 b, u32 c, u32 d)
{
    struct SceneLayer l;
    u8 id = 0;

    l.x00 = gUnk_082EB2B0;
    l.x04 = gUnk_082EB2B8;
    l.x08 = gUnk_082EB244;
    l.x0C = id;
    id++;
    l.x10 = 0x4800;
    l.x14 = 0x3000;
    l.x18 = 0;
    l.x1C = 0;
    l.x20 = 0;
    l.x24 = 0;
    l.x34 = 0x40;
    l.x36 = 0x20;
    l.x38 = 6;
    l.x3A = 3;
    l.x3C = 0x40;
    l.x40 = 0x20;
    l.x42 = 0x400;
    l.x44 = 0x100;
    l.x48 = 0;
    l.x4C = 0x5A;
    sub_08055B2C(a, b, c, d, &l);

    l.x00 = gUnk_080C83A8;
    l.x04 = gUnk_080C83B0;
    l.x08 = gUnk_080C833C;
    l.x0C = id;
    l.x10 = 0x4800;
    l.x14 = 0x3000;
    l.x18 = 0;
    l.x1C = 0;
    l.x20 = 0;
    l.x24 = 0;
    l.x34 = 0x20;
    l.x36 = 0x20;
    l.x38 = 6;
    l.x3A = 3;
    l.x3C = 0x40;
    l.x40 = 0x10;
    l.x42 = 0x200;
    l.x44 = 0x80;
    l.x48 = 0;
    l.x4C = 0x5A;
    sub_08055B2C(a, b, c, d, &l);
}
