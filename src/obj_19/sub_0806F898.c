#include "player.h"

struct Slot4 {
    u8 a;
    u8 b;
    s16 y;
};

struct Fx {
    void *desc;
    u8 x04;
    u8 x05;
    u8 x06;
    u8 flags;
    u16 x08;
    s32 x;
    s32 y;
};

extern u16 gUnk_03000740;
extern u16 gUnk_0300074E;
extern u16 gUnk_03000750;
extern u16 gUnk_03001724;
extern u16 gUnk_030012F4;
extern u8 gUnk_03001B98;
extern u32 gUnk_03000754;
extern u8 gUnk_03001BC8;
extern struct Slot4 gUnk_03000720;
extern struct Slot4 gUnk_03000728[];
extern u8 gUnk_0854301C[];
struct FxFrame {
    u8 x00;
    u8 dur;
    u8 pad[0x22];
};
extern struct FxFrame gUnk_085BD3D8[];
extern struct Player *gPlayer;
extern struct Fx gUnk_03000760[];

void sub_08029DB8(void);
u32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
s8 sub_0806F548(s32 a, s32 b, s32 c);

void sub_0806F898(void)
{
    u8 i;
    gUnk_03000740 = *(volatile u16 *)0x04000000;
    gUnk_0300074E = gUnk_03001724;
    gUnk_03000750 = gUnk_030012F4;
    if (gUnk_03001B98 == 0) {
        u32 *dst;
        sub_08029DB8();
        dst = &gUnk_03000754;
        *dst = sub_08071990(0x8A, 0xC, 0xA, 0x40, 0, 0x80, 0);
    }
    for (i = 0; i < gUnk_03001BC8; i++) {
        gUnk_03000728[i].a = 0;
        gUnk_03000728[i].y = -((gUnk_03001BC8 - i) * 8 + 0x14);
        gUnk_03000728[i].b = gUnk_085BD3D8[gUnk_03000728[i].a].dur;
    }
    gUnk_03000720.a = 0;
    gUnk_03000720.y = -0x14;
    gUnk_03000720.b = gUnk_0854301C[1];
    *((u8 *)gPlayer + 0x99) = 0;
    for (i = 0; i < 8; i++)
        gUnk_03000760[i].flags = 0;
    *(u8 *)0x03000758 = sub_0806F548(-1, 0, 0);
    sub_0806F548(-1, 3, 0);
    sub_0806F548(-1, 6, 0);
}
