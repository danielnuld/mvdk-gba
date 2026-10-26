#include "menu0802.h"

struct Unk90 {
    u8 pad0[0x10];
    u32 x10;
};

extern struct Unk90 gUnk_03000B90;
extern u16 *gUnk_0885C4C4[];

void sub_080064D4(s32 *pos, u16 *h, u16 *dst, s32 n);
void sub_080065F4(s32 *p, s32 w, s32 h, u16 *base, s32 unused, u16 val);
u8 sub_080148F0(u32 a);
void sub_080148A4(u32 a, u32 b);
void sub_0807204C(u32 a, u32 b, u32 c);

void sub_08020BE4(void)
{
    s32 pos[2];
    u32 v;

    v = ++gUnk_030000D4->x14;
    if (v == 0xa || v == 0x16 || v == 0x26 || v == 0x36 || v == 0x4e || v == 0x76) {
        sub_08071990(0x4e, 8, 0x10, 0x40, 0, 0x80, 0);
        pos[0] = gUnk_030000D0->x1 * 9 + 4;
        pos[1] = 5;
        sub_080065F4(pos, gUnk_030000CC->hdr2[0], gUnk_030000CC->hdr2[1], gUnk_0885C4C4[16], 5, 0);
        gUnk_030000D0->x1++;
        if (gUnk_030000D0->x1 == 3)
            gUnk_030000D0->x1 = 0;
        pos[0] = gUnk_030000D0->x1 * 9 + 4;
        sub_080064D4(pos, gUnk_030000CC->hdr2, gUnk_0885C4C4[16], 5);
        if (sub_080148F0(0x100) == 0 && gUnk_030000D4->x14 == 0x76
            && gUnk_030000D8[gUnk_030000D0->x1].kind == 3 && gUnk_03000B90.x10 == 1) {
            gUnk_030000D4->x14 = 0x4e;
            sub_080148A4(0x100, 1);
        }
    } else if (v == 0xb2) {
        pos[0] = gUnk_030000D0->x1 * 9 + 4;
        pos[1] = 5;
        sub_080065F4(pos, gUnk_030000CC->hdr2[0], gUnk_030000CC->hdr2[1], gUnk_0885C4C4[16], 5, 0);
        sub_080064D4(pos, gUnk_030000CC->hdr2, gUnk_0885C4C4[16], 5);
    } else if (v == 0xc8) {
        pos[0] = gUnk_030000D0->x1 * 9 + 4;
        pos[1] = 5;
        sub_080065F4(pos, gUnk_030000CC->hdr2[0], gUnk_030000CC->hdr2[1], gUnk_0885C4C4[16], 5, 0);
        if (gUnk_030000D0->x1 == 0)
            gUnk_030000D4->x4 = 3;
        else if (gUnk_030000D0->x1 == 1)
            gUnk_030000D4->x4 = 0xc;
        else if (gUnk_030000D0->x1 == 2)
            gUnk_030000D4->x4 = 0x15;
        MENU_SETSTATE(8);
        sub_08071990(0xf7, 8, 0x10, 0x40, 0, 0x80, 0);
        sub_0807204C(0x45, 0x80, 0);
    }
}
