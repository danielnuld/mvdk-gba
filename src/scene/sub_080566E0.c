#include "player.h"

struct Unk080566E0 {
    u32 x00;
    s32 x04;
    s32 x08;
};

struct Unk080566E0b {
    u8 pad_00[0x10];
    s32 x10;
    u8 pad_14[0xC];
    s32 x20;
};

extern s32 gUnk_03001BE8;
extern struct Unk080566E0b *gUnk_030019AC;
extern struct Unk080566E0b *gUnk_03001998;
extern s16 gUnk_030012A0;
extern u8 gUnk_03001C24;
void sub_08029E14(void);

void sub_080566E0(struct Unk080566E0 *o)
{
    if (gUnk_03001BE8 >= o->x04 && gUnk_03001BE8 <= o->x08) {
        u32 fl = o->x00;
        if (fl & 2) {
            if (gUnk_03001BE8 == o->x08)
                gUnk_030019AC->x20 = gUnk_030019AC->x10;
            else
                gUnk_030019AC->x20 = (gUnk_030012A0 + 0x1E0) << 7;
        } else if (fl & 1) {
            if (gUnk_03001BE8 == o->x08)
                gUnk_03001998->x20 = gUnk_03001998->x10;
            else
                gUnk_03001998->x20 = (gUnk_030012A0 + 0x1E0) << 7;
        } else if (fl & 4) {
            gUnk_03001C24 = 1;
            if (gUnk_03001BE8 == o->x08)
                sub_08029E14();
        }
    }
}
