#include "player.h"

struct Unk080565C0 {
    u32 x00;
    u16 x04;
    u8 x06;
    u8 x07;
    s32 x08;
    s32 x0C;
};

struct Unk080565C0e {
    u8 pad_00[0x10];
    u8 x10;
    u8 x11;
    u8 pad_12[2];
};

extern s32 gUnk_03001BE8;
extern struct Unk080565C0e *gUnk_03001C18;
void sub_08071E7C(u32 a, u32 b);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

void sub_080565C0(struct Unk080565C0 *o)
{
    if (o->x06 & 2) {
        if (gUnk_03001BE8 < o->x08)
            goto after;
        if (gUnk_03001BE8 <= o->x0C) {
            if (gUnk_03001C18[o->x04].x10) {
                if (gUnk_03001C18[o->x04].x11 && gUnk_03001BE8 != o->x0C)
                    return;
                sub_08071E7C(o->x07, 0);
                gUnk_03001C18[o->x04].x10 = 0;
                return;
            }
            if (gUnk_03001BE8 == o->x0C) {
                sub_08071E7C(o->x07, 0);
                return;
            }
            if (gUnk_03001C18[o->x04].x11 == 0)
                return;
            if (o->x06 & 1)
                sub_08071990(o->x00, 0xC, o->x07, 0x40, 0, 0x80, 0);
            else
                sub_08071990(o->x00, 8, o->x07, 0x40, 0, 0x80, 0);
            gUnk_03001C18[o->x04].x10 = 1;
            return;
        }
    }
    if (gUnk_03001BE8 == o->x08) {
        if (o->x06 & 1)
            sub_08071990(o->x00, 0xC, o->x07, 0x40, 0, 0x80, 0);
        else
            sub_08071990(o->x00, 8, o->x07, 0x40, 0, 0x80, 0);
        return;
    }
after:
    if (gUnk_03001BE8 == o->x0C)
        sub_08071E7C(o->x07, 0);
}
