#include "player.h"

struct Unk080571B0e {
    u8 pad_00[0x50];
};

struct Unk080571B0f {
    u8 pad_000[0x100];
    u8 x100;
    u8 pad_101;
    u8 x102;
    u8 pad_103;
    u16 x104;
    u16 pad_106;
    s32 x108;
    s32 x10C;
};

struct Unk080571B0 {
    u8 pad_00[4];
    u16 x04;
    u16 pad_06;
    struct Unk080571B0e *x08;
    u8 pad_0C[0x18];
    u16 x24;
    u16 pad_26;
    struct Unk080571B0f *x28;
};

extern s32 gUnk_03001BE8;
void sub_08055B2C(u32 a, u32 b, u32 c, u32 d, void *e);
void sub_080351E0(void);
void sub_08034CCC(void *o, u32 a, u32 b, s32 c, u32 d);
void sub_08035108(u32 a);

void sub_080571B0(u32 a, u32 b, u32 c, u32 d, struct Unk080571B0 *o)
{
    u16 i;
    for (i = 0; i < o->x04; i++)
        sub_08055B2C(a, b, c, d, &o->x08[i]);
    sub_080351E0();
    for (i = 0; i < o->x24; i++) {
        struct Unk080571B0f *e = (struct Unk080571B0f *)(i * 0x110 + (u32)o->x28);
        u32 x = e->x100;
        u32 y = e->x102;
        s32 v;
        if (gUnk_03001BE8 >= e->x108 && gUnk_03001BE8 <= e->x10C) {
            if (e->x104)
                v = ((gUnk_03001BE8 - e->x108) * e->x104) >> 8;
            else
                v = -1;
            sub_08034CCC(e, x, y, v, 7);
        }
    }
    sub_08035108(a);
}
