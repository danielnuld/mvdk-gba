#include "snd.h"

struct SndSfx {
    u32 x00;
    u16 x04;
    u16 x06;
    u32 x08;
};

extern u16 gUnk_08D7B10C;
extern struct SndSfx gUnk_08D7B110[];

s32 sub_08072144(void);

s32 sub_08071FE4(void)
{
    s32 i;

    if (sub_08072144())
        return -1;
    for (i = 0; i < gUnk_08D7B10C; i++) {
        if (*(u32 *)PLAYER == gUnk_08D7B110[i].x00)
            return i;
    }
    return -2;
}
