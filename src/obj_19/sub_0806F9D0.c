#include "global.h"

struct FxDesc {
    s16 x0;
    s16 y0;
    u8 pad_04[0x19];
    u8 x1D;
    u16 flags;
    u8 life;
    u8 sound;
    u8 pad_22[6];
};

struct Fx {
    struct FxDesc *desc;
    u8 frame;
    u8 timer;
    u8 x06;
    u8 flags;
    u16 x08;
    u8 pad_0a[2];
    s32 x;
    s32 y;
};

extern u32 gUnk_03000754;
extern s8 gUnk_03000758;
extern struct Fx gUnk_03000760[];
extern s16 gUnk_03000742;
extern s16 gUnk_03000744;

void sub_08040FC0(s32 id, s32 x);
s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
u8 sub_0806F834(struct Fx *f);
u8 sub_0806F7D4(struct Fx *f);
s8 sub_0806F548(s32 a, s32 b, s32 c);

void sub_0806F9D0(void)
{
    s16 i;
    sub_08040FC0(gUnk_03000754, gUnk_03000760[gUnk_03000758].x);
    for (i = 0; i < 8; i++) {
        u32 base = (u32)gUnk_03000760;
        struct Fx *t = (struct Fx *)(i * 0x14 + base);
        if (t->flags & 0x10) {
            struct Fx *o = t;
            if (sub_0806F834(o) || sub_0806F7D4(o)) {
                if (o->desc->sound) {
                    sub_08040FC0(sub_08071990(o->desc->sound, 8, 0x10, 0x40, 0, 0x80, 0), o->x);
                }
                sub_0806F548(i, o->desc->x1D, (u8)o->desc->flags);
                return;
            }
            if (o->desc->flags & 0x200) {
                s16 n = 0;
                if ((o->x >> 8) < gUnk_03000742)
                    o->x += 0x100;
                else if ((o->x >> 8) > gUnk_03000742)
                    o->x += -0x100;
                else
                    n = 1;
                if ((o->y >> 8) < gUnk_03000744)
                    o->y += 0x100;
                else if ((o->y >> 8) > gUnk_03000744)
                    o->y += -0x100;
                else
                    n = n + 1;
                if (n == 2)
                    sub_0806F548(i, o->desc->x1D, (u8)o->desc->flags);
            }
            o->x08 = (o->x08 + 1) & 0xFF;
            if ((o->desc->flags & 0x80) && o->x08 >= o->desc->life) {
                sub_0806F548(i, o->desc->x1D, (u8)o->desc->flags);
                return;
            }
            if ((o->desc->flags & 0x10) && o->x >= (o->desc->x0 << 8) && o->y >= (o->desc->y0 << 8)) {
                if (o->desc->sound) {
                    sub_08040FC0(sub_08071990(o->desc->sound, 8, 0x10, 0x40, 0, 0x80, 0), o->x);
                }
                sub_0806F548(i, o->desc->x1D, (u8)o->desc->flags);
                return;
            }
        }
    }
}
