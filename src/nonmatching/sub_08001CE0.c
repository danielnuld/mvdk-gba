/* NONMATCHING: registers/operand order only (loop pointer in r3 vs r1, tail base copy, add operand order) */
#include "global.h"

struct Rec {
    u8 pad[0xC];
    u16 id;
    u8 w : 7;
    u8 f : 1;
    u8 h;
};

struct R4 {
    u32 x;
};

extern struct Rec *gUnk_0807820C;

s32 sub_08001CE0(s32 *src, s32 id, s32 limit)
{
    s32 n = 0;
    s32 i;

    if (limit > 0) {
        struct Rec *r;

        if (id & 0x8000) {
            s32 key = ((id - 1) >> 7) & 0xFF;

            r = gUnk_0807820C;
            for (i = 0x1000; i != 0; r = (struct Rec *)((u8 *)r + 4), i--) {
                u16 v = r->id;

                if ((v & 0x8000) && (((v - 1) >> 7) & 0xFF) == key)
                    n++;
            }
        } else {
            s32 id1 = id + 1;

            r = gUnk_0807820C;
            for (i = 0x1000; i != 0; r = (struct Rec *)((u8 *)r + 4), i--) {
                if (r->id == id1)
                    n++;
            }
        }
        if (n >= limit)
            return -1;
    }
    i = 0;
    id++;
    if (gUnk_0807820C->id != 0) {
        struct Rec *r = gUnk_0807820C;

        do {
            r = (struct Rec *)((u8 *)r + 4);
            i++;
        } while (r->id != 0);
    }
    ((struct Rec *)((struct R4 *)gUnk_0807820C + i))->w = *src;
    ((struct Rec *)((struct R4 *)gUnk_0807820C + i))->h = src[1];
    ((struct Rec *)((struct R4 *)gUnk_0807820C + i))->id = id;
    return i + 1;
}
