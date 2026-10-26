#include "global.h"

struct WorldSet {
    u32 x00;
    u32 x04;
    u32 x08;
};

struct Unk03000B90 {
    u8 pad[0x12];
    s16 x12;
    u8 pad14[0xC];
    u32 x20;
};

extern s8 gUnk_03000B80;
extern struct Unk03000B90 gUnk_03000B90;
extern struct WorldSet gUnk_080B512C[];
extern struct WorldSet gUnk_080B5174;
extern struct WorldSet gUnk_080B5180;

void sub_08032788();
void sub_08038B18(void)
{
    struct WorldSet *w;
    s32 m;

    if (gUnk_03000B80 == 4) {
        w = &gUnk_080B5174;
    } else if (gUnk_03000B80 == 5) {
        w = &gUnk_080B5180;
    } else {
        w = &gUnk_080B512C[gUnk_03000B90.x12];
    }
    if (gUnk_03000B90.x20 & 2) {
        m = gUnk_03000B90.x12;
        if (m == 3) {
            sub_08032788(0x34);
            return;
        }
        if (m == 4) {
            sub_08032788(0x35, 2);
            return;
        }
        if (m == 5) {
            sub_08032788(0x36, 2);
            return;
        }
    }
    sub_08032788(w->x04, 2);
}
