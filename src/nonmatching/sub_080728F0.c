/* NONMATCHING: logic right; ROM hoists the pool addresses (sb, sl, table in r6) before the k%3 loop and keeps n in r4 / arg in r8, ours allocates differently (register allocation) */
#include "../sound/snd.h"

struct Obj {
    u8 pad00[0x1A];
    u8 x1A;
    u8 pad1B[0xB];
    s16 x26;
    s16 x28;
    u8 pad2A[3];
    s8 x2D;
};

extern s32 gUnk_03000820;
extern s32 gUnk_03000824;
extern s32 gUnk_08B39FC4[];
extern struct Obj *gUnk_03001F28;
extern void (*gUnk_03001EFC)(struct Obj *, u32, u32, u32);

void sub_080728F0(struct Obj *o, u32 a, u32 c)
{
    u32 n = o->x1A;
    s32 save;

    if (n == 0) {
        s8 *p = &o->x2D;
        save = *p;
        if (!(gUnk_03001F10->flags & 0x10))
            *p = 0x20;
        gUnk_03001F28 = o;
        gUnk_03001EFC(o, a, c, gUnk_03000820 == 0);
        *p = save;
    } else {
        s8 *p = &o->x2D;
        s32 k = gUnk_03000824;
        s32 arr[3];

        while (k > 2)
            k -= 3;
        arr[0] = o->x28;
        arr[1] = arr[0] - gUnk_08B39FC4[n >> 4];
        arr[2] = arr[0] - gUnk_08B39FC4[n & 0xF];
        o->x26 = arr[k];
        if (o->x26 < 0x28)
            o->x26 = 0x28;
        save = *p;
        if (!(gUnk_03001F10->flags & 0x10))
            *p = 0x20;
        gUnk_03001F28 = o;
        gUnk_03001EFC(o, a, c, gUnk_03000820 == 0);
        *p = save;
    }
}
