#include "snd.h"

struct Obj {
    u8 pad00[0x1A];
    u8 x1A;
    u8 pad1B[0xB];
    s16 x26;
    s16 x28;
    s16 x2A;
    u8 pad2C;
    s8 x2D;
    u8 pad2E[6];
    u8 x34;
    u8 x35;
    u8 x36;
};

extern s32 gUnk_03000820;
extern s32 gUnk_03000824;
extern struct Obj *gUnk_03001F28;
extern void (*gUnk_03001EFC)(struct Obj *, u32, u32, u32);

void sub_08072B10(struct Obj *o, u32 a, u32 c)
{
    u32 n = o->x1A;
    s32 cur = o->x26;
    s32 tgt = o->x2A;
    s32 save;

    if (n == 0)
        n = o->x36;
    n *= 4;
    if (gUnk_03000824 != 0) {
        if (tgt != 0) {
            if (cur > tgt) {
                cur -= n;
                if (cur <= tgt) {
                    cur = tgt;
                    tgt = 0;
                }
            } else {
                cur += n;
                if (cur >= tgt) {
                    cur = tgt;
                    tgt = 0;
                }
            }
        }
        o->x26 = cur;
        o->x28 = cur;
        o->x2A = tgt;
    }
    save = o->x2D;
    if (!(gUnk_03001F10->flags & 0x10))
        o->x2D = 0x20;
    gUnk_03001F28 = o;
    gUnk_03001EFC(o, a, c, gUnk_03000820 == 0);
    o->x2D = save;
}
