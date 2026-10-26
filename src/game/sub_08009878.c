#include "global.h"

struct S {
    u8 pad[0xD7];
    u8 cnt;
    u8 c8;
    u8 pad2[2];
    u32 idx;
    u8 *ptr;
};
extern struct S gUnk_03000A10;
extern u8 gUnk_03001A30[];
struct E { u8 a; u8 b; u8 pad[0x22]; };
extern struct E gUnk_082EAF00[];
extern u8 gUnk_082EAF98[];

void sub_08009878(void)
{
    u32 n = gUnk_03000A10.cnt;
    u32 i;
    u8 *c8;
    struct E *t;
    u32 *idx;
    if (n == 0) return;
    if (gUnk_03001A30[0] == 0) return;
    if (gUnk_03001A30[1] == 0) return;
    if (gUnk_03001A30[2] == 0) return;
    c8 = &gUnk_03000A10.c8;
    t = gUnk_082EAF00;
    idx = &gUnk_03000A10.idx;
    i = *idx;
    if (*c8 == t[i].b) {
        *c8 = 0;
        if (i <= 2) {
            *idx = i + 1;
        } else {
            if ((gUnk_03000A10.cnt = n - 1) != 0) *idx = 1;
        }
        gUnk_03000A10.ptr = gUnk_082EAF98 + gUnk_082EAF00[gUnk_03000A10.idx].a * 0x80;
    } else {
        *c8 = *c8 + 1;
    }
}
