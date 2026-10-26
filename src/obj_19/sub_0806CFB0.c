#include "player.h"

struct S {
    u16 arr[0x15];
    u16 x2A;
    u32 x2C;
    u32 a[15];
    u32 x6C;
    u32 x70;
    u32 x74;
    u32 x78;
    u32 x7C;
    u32 x80;
    u8 pad_84[2];
    u16 x86;
    u8 pad_88[2];
    u16 x8A;
    u16 x8C;
    u8 pad_8E[2];
    u32 x90;
    u16 x94;
    u16 x96;
    u16 x98;
    u8 pad_9A[2];
    u16 x9C;
    u8 pad_9E[2];
    u8 xA0;
};

extern struct S gUnk_03001D70;
extern u32 gUnk_03001E20[6];
extern struct Player *gUnk_030019AC;
extern u8 gUnk_082F241C[];
extern u8 gUnk_082F3350[];
extern u8 gUnk_082F2648[];
extern u8 gUnk_082F2AA0[];
extern u8 gUnk_082F2EF8[];
extern u8 gUnk_082F357C[];
extern u8 gUnk_082F2874[];
extern u8 gUnk_082F2CCC[];
extern u8 gUnk_082F3124[];
extern u8 gUnk_082F2014[];
extern u8 gUnk_082F20C0[];
extern u8 gUnk_082F216C[];
extern u8 gUnk_082F2218[];
extern u8 gUnk_082F22C4[];
extern u8 gUnk_082F2370[];
extern u8 gUnk_082F37A8[];
extern u8 gUnk_082F2414[];
extern u8 gUnk_082F200C[];
extern u8 gUnk_082F2210[];

u32 sub_0800F0C4(void *t, u16 *a, u32 b, u32 n);

void sub_0806CFB0(u16 *p, u32 q)
{
    u16 i;
    gUnk_03001D70.x90 = 0;
    gUnk_03001D70.x94 = 0;
    gUnk_03001D70.x2A = 0;
    gUnk_03001D70.x96 = 0;
    gUnk_03001D70.x98 = 0;
    gUnk_03001D70.xA0 = 0;
    for (i = 0; i < 0x15; i++)
        gUnk_03001D70.arr[i] = (gUnk_030019AC->x >> 8) + 0x10;
    gUnk_03001D70.x86 = (gUnk_030019AC->x >> 8) + 0x10;
    gUnk_03001D70.x8A = (gUnk_030019AC->x >> 8) + 0x10;
    gUnk_03001D70.x8C = (gUnk_030019AC->x >> 8) + 0x10;
    gUnk_03001D70.x9C = 0xFFFF;
    gUnk_03001D70.x2C = *p;
    gUnk_03001D70.a[0] = sub_0800F0C4(gUnk_082F241C, p, q, 0x200);
    gUnk_03001D70.a[1] = sub_0800F0C4(gUnk_082F3350, p, q, 0x200);
    gUnk_03001D70.a[2] = sub_0800F0C4(gUnk_082F2648, p, q, 0x200);
    gUnk_03001D70.a[3] = sub_0800F0C4(gUnk_082F2AA0, p, q, 0x200);
    gUnk_03001D70.a[4] = sub_0800F0C4(gUnk_082F2EF8, p, q, 0x200);
    gUnk_03001D70.a[5] = sub_0800F0C4(gUnk_082F357C, p, q, 0x200);
    gUnk_03001D70.a[6] = sub_0800F0C4(gUnk_082F2874, p, q, 0x200);
    gUnk_03001D70.a[7] = sub_0800F0C4(gUnk_082F2CCC, p, q, 0x200);
    gUnk_03001D70.a[8] = sub_0800F0C4(gUnk_082F3124, p, q, 0x200);
    gUnk_03001D70.a[9] = sub_0800F0C4(gUnk_082F2014, p, q, 0x80);
    gUnk_03001D70.a[10] = sub_0800F0C4(gUnk_082F20C0, p, q, 0x80);
    gUnk_03001D70.a[11] = sub_0800F0C4(gUnk_082F216C, p, q, 0x80);
    gUnk_03001D70.a[12] = sub_0800F0C4(gUnk_082F2218, p, q, 0x80);
    gUnk_03001D70.a[13] = sub_0800F0C4(gUnk_082F22C4, p, q, 0x80);
    gUnk_03001D70.a[14] = sub_0800F0C4(gUnk_082F2370, p, q, 0x80);
    sub_0800F0C4(gUnk_082F37A8, p, q, 0x20);
    gUnk_03001D70.x6C = gUnk_03001D70.x2C;
    gUnk_03001D70.x70 = (u32)gUnk_082F2414;
    gUnk_03001D70.x74 = gUnk_03001D70.a[8];
    gUnk_03001D70.x78 = (u32)gUnk_082F200C;
    gUnk_03001D70.x7C = gUnk_03001D70.a[11];
    gUnk_03001D70.x80 = (u32)gUnk_082F2210;
    gUnk_03001E20[0] = 0;
    gUnk_03001E20[1] = 0;
    gUnk_03001E20[2] = 0;
    gUnk_03001E20[3] = 0;
    gUnk_03001E20[4] = 0;
    gUnk_03001E20[5] = 0;
}
