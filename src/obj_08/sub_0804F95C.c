#include "player.h"

extern u8 gUnk_03001BA0;
extern struct Player *gUnk_030019AC;
extern s32 gUnk_03000390;
extern s32 gUnk_03001B88;
extern u8 gUnk_0300038C;
extern u8 gUnk_0300038B;
extern u32 gUnk_030019A0;

void sub_08071990(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);

u8 sub_0804F95C(void)
{
    if (gUnk_03001BA0 == 0 && gUnk_030019AC->x54 > 0x1E) {
        gUnk_03000390 = (gUnk_03001B88 - 0x10) << 8;
        gUnk_0300038C = 0;
        gUnk_0300038B = 1;
        sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
        gUnk_030019A0 |= 0x80000;
        return 1;
    }
    return 0;
}
