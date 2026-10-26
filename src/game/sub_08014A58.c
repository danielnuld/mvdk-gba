#include "global.h"

struct Slot {
    s8 x00;
    u8 pad[0x37C - 1];
};
extern struct Slot *gUnk_08078900;
extern u8 *gUnk_080788F4;
extern s8 gUnk_03000BB4;
extern s8 gUnk_03000BBC;

void sub_08014A58(s8 d)
{
    struct Slot *s = &gUnk_08078900[*gUnk_080788F4];
    if (gUnk_03000BB4 == 0) {
        if (gUnk_03000BBC > 0x62 && d > 0) return;
        gUnk_03000BBC += d;
        s->x00 += d;
    }
}
