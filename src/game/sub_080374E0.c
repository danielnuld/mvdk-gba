#include "global.h"

struct AnimFrame {
    u8 x0;
    u8 x1;
    u8 pad2[0x22];
};

struct AnimDef {
    u16 x0;
    u8 pad2[0xA];
    struct AnimFrame *frames;
    u8 pad10[8];
};

struct AnimState {
    u8 pad_00[8];
    s16 x08;
    u8 pad_0A[2];
    s16 x0C;
    s16 x0E;
};

extern u8 gUnk_030002F4;
extern u16 gKeysPressed;
extern u32 gUnk_030009C8;
extern struct AnimState *gUnk_03000304;
extern struct AnimState *gUnk_03000300;
extern struct AnimDef gUnk_086593A0[];

s32 sub_08029C20(void);
void sub_080331FC(void);
s32 sub_08071990(u32, u32, u32, u32, u32, u32, u32);
s32 sub_0802D468();
void sub_080070E8(u32, u32);
void sub_080148A4(u32, u32);

void sub_080374E0(void)
{
    sub_08029C20();
    sub_080331FC();
    if (gUnk_030002F4 == 4 && (gKeysPressed & 9)) {
        sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
        if (gUnk_030009C8 == 3) {
            sub_0802D468(3, 0x29, 8, 1);
            sub_080070E8(0x1E, 1);
            sub_080148A4(1, 1);
        } else {
            sub_080070E8(8, 1);
        }
    }
    {
        struct AnimState *s = gUnk_03000304;
        struct AnimDef *d = &gUnk_086593A0[s->x08];
        if (--s->x0E <= 0) {
            s->x0C++;
            if (s->x0C >= d->x0)
                s->x0C = 0;
            s->x0E = d->frames[s->x0C].x1;
        }
    }
    {
        struct AnimState *s = gUnk_03000300;
        struct AnimDef *d = &gUnk_086593A0[s->x08];
        if (--s->x0E <= 0) {
            s->x0C++;
            if (s->x0C >= d->x0)
                s->x0C = 0;
            s->x0E = d->frames[s->x0C].x1;
        }
    }
}
