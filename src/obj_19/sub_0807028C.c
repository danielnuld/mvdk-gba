#include "global.h"

struct Fx {
    u8 pad[7];
    u8 flags;
    u8 pad_08[0xC];
};

extern u8 gUnk_03001B90;
extern struct Fx gUnk_03000760[];

void sub_0806FEB4(struct Fx *o, u32 a, u32 b, u32 c);
void sub_08070058(u32 a, u32 b, u32 c);

void sub_0807028C(u32 a, u32 b, u32 c)
{
    s16 i;
    switch (gUnk_03001B90) {
    case 2:
        for (i = 0; i < 8; i++)
            if (gUnk_03000760[i].flags & 0x10)
                sub_0806FEB4(&gUnk_03000760[i], a, b, c);
        break;
    case 3:
        for (i = 0; i < 8; i++)
            if (gUnk_03000760[i].flags & 0x10)
                sub_0806FEB4(&gUnk_03000760[i], a, b, c);
        break;
    case 5:
        sub_08070058(a, b, c);
        break;
    }
}
