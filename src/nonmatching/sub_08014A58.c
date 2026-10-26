/* NONMATCHING: registers only (the sum's destination register and operand order in the two adds) */
#include "global.h"

struct Slot {
    s8 x00;
    u8 pad[0x37C - 1];
};
extern struct Slot *gUnk_08078900;
extern u8 *gUnk_080788F4;
extern s8 gUnk_03000BB4;
extern s8 gUnk_03000BBC;

static inline void addv(struct Slot *s, s32 e)
{
    gUnk_03000BBC = e + gUnk_03000BBC;
    s->x00 = e + s->x00;
}

void sub_08014A58(u8 d)
{
    struct Slot *s = &gUnk_08078900[*gUnk_080788F4];
    if (gUnk_03000BB4 == 0) {
        if (gUnk_03000BBC > 0x62 && (s8)d > 0) return;
        addv(s, (s8)d);
    }
}
