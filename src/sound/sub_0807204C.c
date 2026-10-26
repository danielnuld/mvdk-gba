#include "snd.h"

struct SndSfx {
    u32 x00;
    u16 x04;
    u16 x06;
    u32 x08;
};

extern struct SndSfx gUnk_08D7B110[];

void sub_080734F8(void *, u32);
void sub_0807387C(void *, s32, u32, void *);

void sub_0807204C(u32 id, s32 vol, u32 c)
{
    sub_080734F8(PLAYER, gUnk_08D7B110[id].x00);
    vol = (gUnk_08D7B110[id].x04 * vol) >> 7;
    sub_0807387C(PLAYER, vol, c, &gUnk_08D7B110[id].x06);
}
