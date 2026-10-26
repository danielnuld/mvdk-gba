#include "global.h"

struct Obj {
    u8 pad[0x32];
    s16 x32;
};
struct Rec {
    u8 pad[0xE];
    u8 xE:7;
    u8 pad2:1;
    u8 xF;
};
struct Big {
    u8 pad[0x600C];
    u16 tbl[1];
};
extern struct Big *gUnk_0807820C;
extern u8 gUnk_0300196C;
extern u8 gUnk_030019DC;
extern u32 gUnk_030019A0;
extern s8 gUnk_030019E4;
void sub_080035C0(u32 a, u32 b);
void sub_0801B50C(u32 a);
void sub_08041F2C(s32 a);
void sub_0804138C(u32 type, u32 dir, u32 x, u32 y);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

#define REC ((struct Rec *)((u32 *)gUnk_0807820C + (s16)(gUnk_0807820C->tbl[v >> 16] - 1)))

static inline void sw(u32 v, u8 mode, u32 kind, u32 snd)
{
    u32 x, y;
    u8 old = gUnk_0300196C;

    if (old == mode)
        return;
    {
        struct Rec *r = REC;
        x = r->xE << 3;
        y = r->xF << 3;
    }
    gUnk_030019DC = old;
    gUnk_0300196C = mode;
    gUnk_030019A0 |= 0x20000;
    sub_080035C0(mode, gUnk_030019DC);
    sub_0801B50C(1);
    sub_08041F2C(gUnk_030019E4);
    x -= 8;
    y += 8;
    sub_0804138C(kind, 0, x, y);
    sub_08071990(snd, 8, 0x10, 0x40, 0, 0x80, 0);
}

void sub_0802B798(struct Obj *o, u32 v)
{
    u32 k;

    if (o->x32 <= 0)
        return;
    k = 0x7F & v;
    if (k == 9)
        sw(v, 1, 3, 0x38);
    else if (k == 8)
        sw(v, 2, 4, 0x39);
    else if (k == 0xA)
        sw(v, 3, 5, 0x3A);
}
