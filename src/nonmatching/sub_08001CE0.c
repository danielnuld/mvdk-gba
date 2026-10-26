/* NONMATCHING: one register: the 0x8000 mask of the first test gets r3 instead of r1 (later copied to ip); everything else matches. The table is struct Tbl with 4-byte entries at +0xC; indexed loops (not pointer walks) gave the rest. */
#include "global.h"

struct Ent {
    u16 id;
    u8 w : 7;
    u8 f : 1;
    u8 h;
};

struct Tbl {
    u8 pad[0xC];
    struct Ent e[0x1000];
};

extern struct Tbl *gUnk_0807820C;

s32 sub_08001CE0(s32 *src, s32 id, s32 limit)
{
    s32 n = 0;
    s32 i;

    if (limit > 0) {
        if (id & 0x8000) {
            s32 key = ((id - 1) >> 7) & 0xFF;

            for (i = 0; i < 0x1000; i++) {
                u16 v = gUnk_0807820C->e[i].id;

                if ((v & 0x8000) && (((v - 1) >> 7) & 0xFF) == key)
                    n++;
            }
        } else {
            for (i = 0; i < 0x1000; i++) {
                if (gUnk_0807820C->e[i].id == id + 1)
                    n++;
            }
        }
        if (n >= limit)
            return -1;
    }
    for (i = 0; gUnk_0807820C->e[i].id != 0; i++)
        ;
    id++;
    gUnk_0807820C->e[i].w = *src;
    gUnk_0807820C->e[i].h = src[1];
    gUnk_0807820C->e[i].id = id;
    return i + 1;
}
