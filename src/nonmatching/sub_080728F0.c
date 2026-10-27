/* NONMATCHING: the shared tail as a static inline Play() keeps the two arms separate as in the ROM (no cross-jump). Left: register allocation in the n!=0 arm: gcse hoists the pool addresses (F10, F28, EFC, 820, table) above the k%3 loop; the ROM keeps F10/F28/table in sb/sl/r6 and o+0x2D in r7 and reloads 820, ours keeps 820 in sl and spills o+0x2D to the stack
 * Round 7: goto loop, for loop, do-while around the call or the &o->x2D pointer: no improvement. */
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

static inline void Play(struct Obj *o, u32 a, u32 c)
{
    s8 *p = &o->x2D;
    s32 save = *p;
    if (!(gUnk_03001F10->flags & 0x10))
        *p = 0x20;
    gUnk_03001F28 = o;
    gUnk_03001EFC(o, a, c, gUnk_03000820 == 0);
    *p = save;
}

void sub_080728F0(struct Obj *o, u32 a, u32 c)
{
    u32 n = o->x1A;

    if (n == 0) {
        Play(o, a, c);
    } else {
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
        Play(o, a, c);
    }
}
