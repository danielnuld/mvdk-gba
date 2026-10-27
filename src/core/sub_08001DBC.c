#include "global.h"

u8 sub_08038BA4(u8 id);

struct Cell {
    u8 pad_00[0xC];
    u16 id;
};

struct Level {
    u8 pad_00[0x600C];
    u16 map[0x1000];
};

struct State {
    u8 pad0[0x78];
    u32 list[1];
};

struct Act {
    u8 pad_00[4];
    u8 type;
};

struct Tab {
    u8 pad_00[0x108];
    u32 p[1];
};

struct Cnt {
    u32 pad;
    u32 a;
    u32 b;
};

extern u8 *gUnk_03000924;
extern struct Cnt gUnk_03000940;
extern u8 *gUnk_0807820C;
extern u8 *gUnk_08078210;

u32 sub_08001DBC(s32 *pos, s32 w, s32 yoff, u8 id)
{
    u32 need;
    s32 n;
    u32 i;
    s32 j;
    u32 k;

    need = sub_08038BA4(id);
    if (need != 0) {
        n = 0;
        for (i = 0; i < gUnk_03000940.b && ((id + 1) | 0x8000) != ((struct State *)(gUnk_03000924 + i * 4))->list[0]; i++)
            ;
        for (i = 0; (s32)i <= 0xFFF; i++) {
            s32 r = ((struct Cell *)(gUnk_0807820C + (i << 2)))->id;

            if (r & 0x8000) {
                if ((((r - 1) >> 7) & 0xFF) == id)
                    n++;
                for (k = 0; k < gUnk_03000940.a; k++)
                    ;
            }
        }
        if (n >= (s32)need)
            return 0;
        if (pos != NULL) {
            if ((*(u32 *)(gUnk_03000924 + 0x348) & 0xFFFF7FFF) == id + 1
                || (*(u32 *)(gUnk_03000924 + 0x34C) & 0xFFFF7FFF) == id + 1) {
                s32 base = (pos[1] + yoff) * 0x40;

                for (j = 0; j < w; j++) {
                    u32 t = ((struct Level *)gUnk_0807820C)->map[base + j + pos[0]];

                    if (t == 0)
                        return 0;
                    {
                        struct Cell *c = (struct Cell *)(gUnk_0807820C + (t - 1) * 4);
                        t = c->id;
                    }
                    if (t & 0x8000)
                        return 0;
                    t--;
                    if (((struct Act *)((struct Tab *)gUnk_08078210)->p[t])->type > 2)
                        return 0;
                }
            }
        }
    }
    return 1;
}
