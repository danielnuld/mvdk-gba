#include "obj19.h"

extern u16 gUnk_03001930;
extern u8 gUnk_0300192C[];
extern const u8 gUnk_081C1A20[];
extern const u8 gUnk_081C209C[];
extern const u8 gUnk_081C1C70[];
extern const u8 gUnk_081C216C[];
extern const u8 gUnk_08208514[];

u32 sub_0800F0C4(const void *src, void *a, void *b, u32 size);

void sub_0806B600(void)
{
    gUnk_030006E4->x190 = gUnk_03001930;
    gUnk_030006E4->x194 = sub_0800F0C4(gUnk_081C1A20, &gUnk_03001930, gUnk_0300192C, 0x200);
    gUnk_030006E4->x198 = sub_0800F0C4(gUnk_081C209C, &gUnk_03001930, gUnk_0300192C, 0x80);
    gUnk_030006E4->x19C = sub_0800F0C4(gUnk_081C1C70, &gUnk_03001930, gUnk_0300192C, 0x400);
    gUnk_030006E4->x1A0 = sub_0800F0C4(gUnk_081C216C, &gUnk_03001930, gUnk_0300192C, 0x100);
    sub_0800F0C4(gUnk_08208514, &gUnk_03001930, gUnk_0300192C, 0x400);
}
