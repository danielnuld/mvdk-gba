#include "player.h"

struct EffectAnim {
    u8 pad_00[0x14];
    u16 x14;
};

/* one of the 5 effect slots allocated at gUnk_03000330 (sub_08041ED8, 0x1CC bytes) */
struct Effect {
    u8 pad_00[0x8];
    u16 x08;
    u8 pad_0A[0x2];
    u8 x0C;
    u8 pad_0D[0x3C - 0xD];
    u32 x3C;
    u8 pad_40[0x8];
    struct EffectAnim *x48;
    u8 pad_4C[0xC];
    u8 x58;
    u8 pad_59[0x3];
};

extern struct Effect *gUnk_03000330;
extern u8 gUnk_03001A60;
extern u32 gUnk_03001A1C;

u8 sub_08041BFC(struct Effect *, struct Effect *);

void sub_08041688(void)
{
    struct Effect *e = gUnk_03000330;
    u8 i;

    for (i = 0; i < 5; i++, e++) {
        struct Effect *q;

        if (e->x58 == 1) {
            q = e;
            if (!sub_08041BFC(e, e) && gUnk_03001A60 == 0 && !(gUnk_03001A1C & 0x1100) && e->x48->x14 != 0) {
                if (++e->x08 >= e->x48->x14) {
                    if (e->x3C & 1)
                        e->x08 = e->x48->x14 - 1;
                    else
                        e->x08 = 0;
                    q->x0C |= 2;
                }
            }
        }
    }
}
