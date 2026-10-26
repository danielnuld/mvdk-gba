#include "global.h"

struct Hook {
    u8 pad[0x18];
    void (*fn)(void *, void *, void *, s32);
};
extern struct Hook gUnk_03000C90;
extern u8 gUnk_03000C70[];
extern u8 gUnk_0807BA68[];
extern s16 gUnk_0300015A;

void sub_0802BEA4(u8 flag)
{
    if (gUnk_03000C90.fn != 0) {
        gUnk_03000C90.fn(&gUnk_03000C90, gUnk_03000C70, gUnk_0807BA68, gUnk_0300015A);
        if (flag != 0) {
            gUnk_0300015A--;
            if (gUnk_0300015A < 0)
                gUnk_0300015A = 0x63;
        }
    }
}
