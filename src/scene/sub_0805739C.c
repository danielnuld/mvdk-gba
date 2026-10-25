#include "player.h"

struct Unk0805739Ce {
    u32 x00;
    u8 pad_04[0x30];
};

struct Unk0805739C {
    u16 x00;
    struct Unk0805739Ce *x04;
};

extern u16 gUnk_03001BF8;
extern u32 gUnk_03001BE8;
extern void (*gUnk_03000A00)(void);
void sub_08057034(struct Unk0805739Ce *e);
void sub_08056FD8(struct Unk0805739Ce *e);

void sub_0805739C(struct Unk0805739C *o)
{
    sub_08057034(o->x04 + gUnk_03001BF8);
    if (gUnk_03001BE8 == o->x04[gUnk_03001BF8].x00) {
        gUnk_03001BF8++;
        if (gUnk_03001BF8 == o->x00) {
            gUnk_03001BF8--;
            gUnk_03000A00();
        } else {
            sub_08056FD8(o->x04 + gUnk_03001BF8);
        }
    }
}
