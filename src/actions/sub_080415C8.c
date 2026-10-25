#include "player.h"

struct EffectFrame {
    u8 pad_00[2];
    s8 x02;
    u8 x03;
    u8 pad_04[0x20];
};

struct Effect {
    u8 pad_00[2];
    u8 x02;
    u8 pad_03[0x15];
    s32 x18;
    s32 x1C;
    u8 pad_20[0xF];
    s8 x2F;
    u8 pad_30[0x10];
    struct OamData oam;
    u8 pad_48[4];
    struct EffectFrame *x4C;
    u8 pad_50[8];
    u8 x58;
    u8 pad_59[3];
};

extern struct Effect *gUnk_03000330;

void sub_08041550(struct Effect *e);

void sub_080415C8(void)
{
    struct Effect *e = gUnk_03000330;
    u8 i;

    for (i = 0; i < 5; i++, e++) {
        if (e->x58 == 1) {
            struct Effect *f = e;
            sub_08041550(e);
            if (e->x2F == 0)
                e->oam.x = (u16)(e->x18 >> 8) - e->x4C[e->x02].x02;
            else
                e->oam.x = (u16)(e->x18 >> 8) + e->x4C[e->x02].x02;
            f->oam.y = (f->x1C >> 8) + f->x4C[f->x02].x03;
        }
    }
}
