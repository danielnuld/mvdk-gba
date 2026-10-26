#include "global.h"

struct G {
    u8 pad0[0x114C];
    u8 x114C;
};

extern struct G *gUnk_030000FC;
extern u8 *gUnk_080788FC;

void sub_0802A164(void);

void sub_0802904C(void)
{
    if ((gUnk_030000FC->x114C & 0x3F) != (*gUnk_080788FC & 0x3F))
        sub_0802A164();
}
