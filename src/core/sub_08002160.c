#include "global.h"

struct Ent {
    u16 f;
    u8 x:7;
    u8 hi:1;
    u8 y;
};

struct Map {
    s32 head;
    u8 pad[8];
    struct Ent ents[0x1000];
    u16 l0[0x1000];
    u16 l1[0x1000];
    u16 l2[0x1000];
};

struct Tbl {
    u8 pad[0x108];
    u8 *obj[1];
};

extern struct Map *gUnk_0807820C;
extern struct Tbl *gUnk_08078210;
extern u16 gUnk_03000E60;

s32 sub_08040D94(u32);
s32 sub_08040DCC(u32);
void sub_08039B64(u32);
void sub_080020A4(s32 *, u8 *);

void sub_08002160(s32 *p)
{
    s32 pos[2];
    u16 idx;
    u16 i;
    u16 f;

    {
        s32 n = p[1] * 0x40 + p[0];
        idx = gUnk_0807820C->l1[n];
    }
    if (idx == 0)
        return;
    i = idx - 1;
    pos[0] = gUnk_0807820C->ents[i].x;
    pos[1] = gUnk_0807820C->ents[i].y;
    f = gUnk_0807820C->ents[i].f;
    if (f & 0x8000) {
        u16 t = (f & 0x7FFF) - 1;
        u32 id = t & 0x7F;
        s32 cols = sub_08040D94(id);
        s32 rows = sub_08040DCC(id);
        s32 r, c;
        s32 *q;

        sub_08039B64(id);
        q = pos;
        for (r = 0; r < rows; r++) {
            s32 j = (r + q[1]) * 0x40 + q[0];

            for (c = 0; c < cols; c++, j++) {
                s32 y = r + q[1];
                s32 k = ((y >> 5) * 0x20 + (y & 0x1F)) * 0x20;
                s32 x = c + q[0];
                k += (x >> 5) * 0x400 + (x & 0x1F);

                gUnk_0807820C->l1[j] = 0;
                gUnk_0807820C->l2[k] = gUnk_03000E60;
            }
        }
    } else {
        sub_080020A4(pos, gUnk_08078210->obj[f - 1]);
    }
    gUnk_0807820C->ents[i].f = 0;
    gUnk_0807820C->ents[i].x = 0;
    gUnk_0807820C->ents[i].y = 0;
}
