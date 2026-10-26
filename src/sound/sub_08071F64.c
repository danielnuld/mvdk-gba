#include "snd.h"

struct SndSfx {
    u32 x00;
    u16 x04;
    u16 x06;
    u32 x08;
};

extern struct SndSfx gUnk_08D7B110[];

u16 sub_08071F64(u32 i)
{
    return gUnk_08D7B110[i].x04;
}
