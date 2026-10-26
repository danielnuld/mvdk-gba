#include "global.h"

struct Unk08031D44 {
    s32 x00;
    void *x04;
    s32 x08;
    u8 pad_0C[4];
    struct {
        void *p;
        s32 q;
    } e[1];
};

u32 sub_08034CCC(void *o, u32 a, u32 b, s32 c, u32 d);
void *sub_08031A38(void *);

void sub_08031D44(u32 a, struct Unk08031D44 *b, u32 c, void *d)
{
    s32 i;

    if (*((u8 *)b + 0x25) != 0) {
        c = sub_08034CCC(sub_08031A38(0), 0xFFFF8001, c, -1, 2);
    }
    if (b->x04 != 0) {
        c = sub_08034CCC(b->x04, 0xFFFF8001, c, -1, 2);
    }
    if (*((u8 *)b + 0x26) != 0) {
        c = sub_08034CCC(sub_08031A38(d), 0xFFFF8001, c, -1, 2);
    }
    if (b->x00 != 1) {
        c += 0x14;
        for (i = 0; i < b->x08; i++) {
            if (b->e[i].p != 0) {
                c = sub_08034CCC(b->e[i].p, 0xFFFF8001, c, -1, i == a ? 2 : 3);
            }
        }
    }
}
