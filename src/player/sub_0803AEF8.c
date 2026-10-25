#include "player.h"

extern u32 gUnk_03001A1C;

void sub_0804138C(u32 type, s32 dir, u16 x, u16 y);

/* (((u32)(v << 16) - (k << 16)) >> 16 <= 1) is (u16)(v - k) <= 1, i.e. v is k or k + 1, written the way
 * agbcc needs to emit lsls/adds/lsrs (the plain (u16) cast gives subs/lsls/lsrs) */
void sub_0803AEF8(struct Player *p, u16 a, u16 b)
{
    if (p->x00 == 0) {
        s16 t = b;

        if (t == 0x1B || t == 0x1F)
            sub_0804138C(0, -1, (p->x >> 8) + 8, (p->y >> 8) + 16);
        else if (t == 0x1E0 || t == 0x134 || t == 0x1D6 || t == 0x10A || t == 0x141 || t == 0x145)
            sub_0804138C(2, 0, p->x >> 8, (p->y >> 8) + 6);
        else if (t == 0x1E1 || t == 0x136 || t == 0x1D7 || t == 0x10B || t == 0x143 || t == 0x146)
            sub_0804138C(2, 1, (p->x >> 8) + 24, (p->y >> 8) + 6);
        else if (t == 0x1D4)
            sub_0804138C(6, 0, (p->x >> 8) - 22, p->y >> 8);
        else if (t == 0x1D5)
            sub_0804138C(6, 1, (p->x >> 8) + 20, p->y >> 8);
        else if (t == 0x19)
            sub_0804138C(9, 0, (p->x >> 8) - 8, p->y >> 8);
        else if (t == 0x1A)
            sub_0804138C(9, 1, (p->x >> 8) + 12, p->y >> 8);
        else if (t == 0xF6 || t == 0xF4 || t == 0x1CF || t == 0xF7 || t == 0xF5 || t == 0x1D2)
            sub_0804138C(7, -1, (p->x >> 8) + 8, p->y >> 8);
        else if (t == 0x11A || t == 0x22C || t == 0x1CE || t == 0x1CF || t == 0x1D0 || t == 0x13A || t == 0x210
                 || t == 0x13F || t == 0x11B || t == 0x232 || t == 0x1D1 || t == 0x1D2 || t == 0x1D3 || t == 0x13B
                 || t == 0x21E || t == 0x140)
            sub_0804138C(8, -1, p->x >> 8, p->y >> 8);
        else if (t == 0x19 || t == 0xFC || t == 0x10C || t == 0x1D || t == 0x1A || t == 0xFD || t == 0x10D
                 || t == 0x21)
            sub_0804138C(9, -1, p->x >> 8, p->y >> 8);
        else if (t == 0x44 || t == 0x46 || t == 0x42)
            sub_0804138C(1, -1, (p->x >> 8) - 16, p->y >> 8);
        else if (t == 0x24 || t == 0x27 || t == 0x4D || t == 0x4E) {
            if (!(gUnk_03001A1C & 0x800))
                sub_0804138C(11, -1, p->x >> 8, p->y >> 8);
        }
    } else if (p->x00 == 0xAA) {
        if (b == 5)
            sub_0804138C(9, -1, (p->x >> 8) - 8, (p->y >> 8) - 16);
    } else if (p->x00 == 0x78) {
        if (b == 5 && a == 6)
            sub_0804138C(9, -1, (p->x >> 8) - 2, p->y >> 8);
    } else if (p->x00 == 0x81) {
        if (b == 5 && a == 6)
            sub_0804138C(9, -1, (p->x >> 8) - 2, p->y >> 8);
    } else if (p->x00 == 0x82) {
        if (b == 5 && a == 6)
            sub_0804138C(9, -1, (p->x >> 8) - 2, p->y >> 8);
    } else if (p->x00 == 0x83) {
        if (b == 0x83 && a == 0x83)
            sub_0804138C(9, -1, (p->x >> 8) - 2, p->y >> 8);
    } else if (p->x00 == 0x84) {
        if (b == 0x84 && a == 0x84)
            sub_0804138C(9, -1, (p->x >> 8) - 2, p->y >> 8);
    } else if (p->x00 == 0x85) {
        if (b == 0x85 && a == 0x85)
            sub_0804138C(9, -1, (p->x >> 8) - 2, p->y >> 8);
    } else if (p->x00 == 0x86) {
        if (b == 0x86 && a == 0x86)
            sub_0804138C(9, -1, (p->x >> 8) - 2, p->y >> 8);
    } else if (p->x00 == 0x79) {
        if (((u32)(a << 16) - 0x40000) >> 16 <= 1 && ((u32)(b << 16) - 0x20000) >> 16 <= 1)
            sub_0804138C(9, -1, (p->x >> 8) - 10, (p->y >> 8) - 16);
    } else if (p->x00 == 0x7A) {
        if (((u32)(b << 16) - 0x130000) >> 16 <= 1)
            sub_0804138C(0x11, -1, p->x >> 8, p->y >> 8);
    }
}
