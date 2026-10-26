/* NONMATCHING: logic right; ROM clobbers r2 with the base value (param c saved in r8) and swaps the row/idx registers (r5/r4), ours keeps c in r2 (register allocation) */
#include "../sound/snd.h"

struct Obj {
    u8 pad00[0x1A];
    u8 x1A;
    u8 pad1B[0xB];
    s16 x26;
    s16 x28;
    u8 pad2A[3];
    s8 x2D;
    u8 pad2E[9];
    u8 x37;
    u8 pad38[0xC];
    u8 x44;
    u8 pad45[3];
    s16 x48;
};

extern s32 gUnk_03000820;
extern s32 gUnk_08B39C1C[][64];
extern struct Obj *gUnk_03001F28;
extern void (*gUnk_03001EFC)(struct Obj *, u32, u32, u32);

void sub_08072BA8(struct Obj *o, u32 a, u32 c)
{
    s32 n = o->x1A;
    s32 base = o->x28;
    s32 *row = gUnk_08B39C1C[o->x44];
    s32 idx = o->x48;
    s32 save;
    s32 lo, hi;

    if (n == 0)
        n = o->x37;
    lo = (n & 0xF) * 2;
    hi = (n >> 4) & 0xF;
    o->x26 = base + ((row[idx] * lo) >> 16);
    if (o->x26 < 0x28)
        o->x26 = 0x28;
    else if (o->x26 > 0x1E00)
        o->x26 = 0x1E00;
    idx = (idx + hi) & 0x3F;
    o->x48 = idx;
    save = o->x2D;
    if (!(gUnk_03001F10->flags & 0x10))
        o->x2D = 0x20;
    gUnk_03001F28 = o;
    gUnk_03001EFC(o, a, c, gUnk_03000820 == 0);
    o->x2D = save;
}
