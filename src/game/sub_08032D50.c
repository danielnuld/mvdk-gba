#include "global.h"

struct Unk08032D50 {
    u8 pad_00[0x40];
    u32 x40;
    u8 pad_44[10];
    u16 x4E;
    u16 x50;
    u16 x52;
    u16 x54;
    u16 x56;
};

extern u8 *gUnk_03000E94;

void sub_08032D50(struct Unk08032D50 *s)
{
    u8 i;
    u32 n;

    if (s->x4E & 0x100) {
        *(volatile u16 *)0x04000008 = s->x50;
    }
    if (s->x4E & 0x200) {
        *(volatile u16 *)0x0400000A = s->x52;
        *(volatile u16 *)0x0400000A &= 0xFFFC;
        *(volatile u16 *)0x0400000A |= 2;
    }
    if (s->x4E & 0x400) {
        *(volatile u16 *)0x0400000C = s->x54;
        *(volatile u16 *)0x0400000C &= 0xFFFC;
        *(volatile u16 *)0x0400000C |= 0x2001;
    }
    if (s->x4E & 0x800) {
        *(volatile u16 *)0x0400000E = s->x56;
    }
    *(volatile u16 *)0x04000000 = s->x4E;
    for (i = 0, n = s->x40; i < 4; i++) {
    }
    if (n != 0) {
        gUnk_03000E94 = (u8 *)s + n * 0x6C;
    }
}
