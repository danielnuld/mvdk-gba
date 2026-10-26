#include "snd.h"

void sub_080734F8(void *, u32);
void sub_0807387C(void *, u32, u32, u32);

void sub_08071FA0(u32 a, u32 b, u32 c, u32 d)
{
    sub_080734F8(PLAYER, a);
    sub_0807387C(PLAYER, b, c, d);
}
