#include "global.h"

struct Slot { u8 pad[0x10]; u8 name[0x20]; u8 rest[0xBD0]; };
struct Gd {
    u32 cnt;
    u16 h4[12];
    u32 x1C[12];
    u8 x4C[12];
    u8 x58[12];
    u16 x64;
    u16 x66;
    struct Slot s[1];
};

extern struct Gd *gUnk_0807CA94;

u32 sub_0802F090(u8 *name)
{
    u32 i;
    s32 j;

    for (i = 0; i < gUnk_0807CA94->cnt; i++) {
        struct Slot *s = &gUnk_0807CA94->s[gUnk_0807CA94->x58[i]];
        j = 0;
        if (s->name[0] == name[0]) {
            for (;;) {
                j++;
                if (j > 0x1f) break;
                if (s->name[j] != name[j]) break;
            }
        }
        if (j > 0x1f) return gUnk_0807CA94->x4C[i] + 1;
    }
    return 0;
}
