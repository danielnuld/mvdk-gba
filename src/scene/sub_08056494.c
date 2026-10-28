#include "player.h"

struct Unk08056494 {
    u16 x00;
    u16 x02;
    u32 x04;
    u32 x08;
    u32 x0C;
};

struct Unk08056494b {
    u8 pad_00[0x10];
    s32 x10;
    s32 x14;
    u8 pad_18[0x4C];
    s16 *x64;
};

extern u8 gUnk_03001C34;
extern struct Unk08056494b *gUnk_03001998;
extern struct Unk08056494b *gUnk_03001960;
extern struct Unk08056494b *gUnk_030019AC;
extern s16 gUnk_030012A0;
extern s16 gUnk_03001710;
void sub_08034238(void);
void sub_0803425C(u32 a, u32 b, u32 c);
void sub_08033FAC(s16 x, s16 y);

void sub_08056494(struct Unk08056494 *o)
{
    s32 l, r, t, b;
    gUnk_03001C34 = 0;
    /* one copy per object; cross-jumping merges the three after the symbol load */
#define CALC(P) {                                      \
        s16 *q = (P)->x64;                             \
        l = (((P)->x10 + q[2]) >> 7) + o->x00;         \
        r = (((P)->x10 + q[3]) >> 7) + o->x00;         \
        t = (((P)->x14 + q[0]) >> 7) + o->x02;         \
        b = (((P)->x14 + q[1]) >> 7) + o->x02;         \
    }
    if (o->x04 & 0x20)
        CALC(gUnk_03001998)
    else if (o->x04 & 0x10)
        CALC(gUnk_03001960)
    else if (o->x04 & 8)
        CALC(gUnk_030019AC)
    else
        goto simple;
    goto done;
simple:
    l = o->x00;
    r = l;
    t = o->x02;
    b = t;
done:
    if (o->x04 & 4) {
        if (r - gUnk_030012A0 <= 0x1E0 && l - gUnk_030012A0 > 0
            && b - gUnk_03001710 <= 0x140 && b - gUnk_03001710 > 0)
            return;
    }
    if (o->x04 & 1) {
        gUnk_03001C34 = 1;
        sub_08034238();
        sub_0803425C((l + r) * 0x40 - 0x7800, (t + b) * 0x40 - 0x5000, o->x0C - o->x08);
    } else if (o->x04 & 2) {
        sub_08033FAC(((l + r) >> 1) - 0xF0, ((t + b) >> 1) - 0xA0);
    }
}
