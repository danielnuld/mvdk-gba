#include "global.h"

struct Unk0802D614 {
    u8 pad_00[6];
    u16 x06;
};

extern struct Unk0802D614 *gUnk_030001C0;
extern u32 gUnk_030001B4;
extern u8 *gUnk_030001BC;
extern u32 gUnk_030001B8;
extern u32 gUnk_030001A8;
extern u8 *gUnk_030001AC;
extern u32 gUnk_030001B0;
extern u8 gUnk_0807C850[];

void sub_080070E8(u32, u32);
s32 sub_08031944(struct Unk0802D614 *);
void sub_08031978(struct Unk0802D614 *);
s32 sub_0802F090(void *);

void sub_0802D614(struct Unk0802D614 *p)
{
    s32 r;

    sub_080070E8(0x1A, 0);
    gUnk_030001C0 = p;
    gUnk_030001B4 = 1;
    *gUnk_030001BC = 0;
    p = gUnk_030001C0;
    if (p->x06 == 1) {
        if (sub_08031944(p) == 2) {
            r = 6;
        } else if (sub_08031944(p) == 1) {
            r = 7;
        } else {
            sub_08031978(p);
            r = 5;
        }
    } else {
        s32 t = sub_0802F090((u8 *)p + 0x10);
        r = -1;
        if (t != 0)
            r = 3;
    }
    gUnk_030001B8 = 0;
    if (r == -1) {
        gUnk_030001A8 = 4;
    } else if (r == 3) {
        gUnk_030001A8 = 5;
    } else {
        gUnk_030001A8 = 6;
        gUnk_030001AC = gUnk_0807C850 + r * 0x28;
        gUnk_030001B0 = 0;
    }
}
