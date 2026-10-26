#include "global.h"

struct Unk08032814 {
    struct {
        u32 x00;
        u16 x04;
        u16 pad;
    } e[4];
    u8 x20[4];
    u8 pad_24[0xA];
    u8 x2E;
    u8 pad_2F[5];
};

void *memset(void *, int, u32);
u16 sub_08032814(void *o, u32 a);

u16 sub_08032EB8(u32 a)
{
    struct Unk08032814 s;

    memset(&s, 0, sizeof(s));
    s.e[0].x00 = a;
    s.e[0].x04 = 2;
    return sub_08032814(&s, 0);
}
