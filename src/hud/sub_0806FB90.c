#include "player.h"

struct Slot4 {
    u8 a;
    u8 b;
    s16 x;
};

struct FxFrame {
    u8 x00;
    u8 dur;
    u8 pad[0x22];
};

extern u8 gUnk_03001BC8;
extern struct Slot4 gUnk_03000720;
extern struct Slot4 gUnk_03000728[];
extern struct FxFrame gUnk_085BD3D8[];
extern struct FxFrame gUnk_0854301C[];
extern struct Player *gPlayer;
extern struct Player *gUnk_03001BB0[];
extern struct Player *gUnk_030019AC;
extern u32 gUnk_03000754;
extern u8 gUnk_03000A10[];
extern u8 gUnk_03001B90;

void sub_08040FC0(s32 id, s32 x);

static inline void step(struct Slot4 *s, struct FxFrame *t, s32 n)
{
    s->b--;
    if (s->b == 0) {
        s->a++;
        if (s->a >= n)
            s->a = 0;
        s->b = t[s->a].dur;
    }
}

void sub_0806FB90(void)
{
    u8 i;
    for (i = 0; i < gUnk_03001BC8; i++) {
        step(&gUnk_03000728[i], gUnk_085BD3D8, 12);
        if (gUnk_03000728[i].x << 8 < gUnk_03001BB0[i]->x)
            gUnk_03000728[i].x = gUnk_03000728[i].x + 1;
        else
            gUnk_03000728[i].x = gUnk_03001BB0[i]->x >> 8;
    }
    step(&gUnk_03000720, gUnk_0854301C, 0x18);
    if (gUnk_03000720.x << 8 < gUnk_030019AC->x) {
        gUnk_03000720.x = gUnk_03000720.x + 1;
        *((u8 *)gPlayer + 0x99) = 0;
        sub_08040FC0(gUnk_03000754, gUnk_03000720.x << 8);
    } else {
        gUnk_03000A10[0x30] = 1;
        *((u8 *)gPlayer + 0x99) = 1;
        gUnk_03001B90 = 0;
    }
}
