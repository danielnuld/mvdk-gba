#include "global.h"

struct E {
    u8 x00, x01, x02, x03, x04, x05;
    u16 x06;
};
struct F {
    u8 pad[0x108];
    u8 *x108[1];
};
extern struct E *gUnk_030002FC;
extern struct F *gUnk_030002F0;

void sub_080379BC(u8 a, u8 b)
{
    struct E *e = &gUnk_030002FC[a];
    u8 *s;
    e->x00 = 0;
    s = gUnk_030002F0->x108[b];
    e->x01 = s[0xB];
    e->x05 = s[0xA];
    e->x04 = b;
    e->x06 = 0;
    e->x02 = s[0xC];
    e->x03 = s[0xD];
}
