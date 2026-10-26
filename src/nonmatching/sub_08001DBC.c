/* NONMATCHING: the 0x1000-record counting loop is not strength-reduced/hoisted in the ROM (loop opts apparently off for it); registers differ */
#include "global.h"

u8 sub_08038BA4(u8 id);

struct Rec {
    u8 pad[0xC];
    u16 id;
};

struct Map {
    s32 head;
    u8 pad[0x6008];
    u16 tiles[0x1000];
};

struct State {
    u8 pad0[0x78];
    u32 list[1];
};

struct S4 {
    u32 x;
};

struct SL {
    u8 pad[0x78];
    u32 v;
};

struct Tbl {
    u8 pad[0x108];
    u8 *obj[1];
};

struct Cnt {
    u32 pad;
    u32 a;
    u32 b;
};

extern struct State *gUnk_03000924;
extern struct Cnt gUnk_03000940;
extern struct Map *gUnk_0807820C;
extern struct Tbl *gUnk_08078210;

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
        i = 0;
        if ((u32)n < gUnk_03000940.b) {
            u32 v = (id + 1) | 0x8000;

            if (v != gUnk_03000924->list[0]) {
                while (++i < gUnk_03000940.b) {
                    if (v == ((struct SL *)((struct S4 *)gUnk_03000924 + i))->v)
                        break;
                }
            }
        }
        i = 0;
        do {
            u16 r = ((struct Rec *)((struct S4 *)gUnk_0807820C + i))->id;

            i++;
            if (r & 0x8000) {
                if ((((r - 1) >> 7) & 0xFF) == id)
                    n++;
                for (k = 0; k < gUnk_03000940.a; k++)
                    ;
            }
        } while ((s32)i <= 0xFFF);
        if (n >= (s32)need)
            return 0;
        if (pos != NULL) {
            if ((gUnk_03000924->list[0x348 / 4 - 0x78 / 4] & 0xFFFF7FFF) == id + 1
                || (gUnk_03000924->list[0x34C / 4 - 0x78 / 4] & 0xFFFF7FFF) == id + 1) {
                s32 base = (pos[1] + yoff) * 0x40;

                for (j = 0; j < w; j++) {
                    u32 t = gUnk_0807820C->tiles[base + j + pos[0]];
                    u16 f;

                    if (t == 0)
                        return 0;
                    f = ((struct Rec *)((u8 *)gUnk_0807820C + (t - 1) * 4))->id;
                    if (f & 0x8000)
                        return 0;
                    if (gUnk_08078210->obj[f - 1][4] > 2)
                        return 0;
                }
            }
        }
    }
    return 1;
}
