/* NONMATCHING: loop/register structure differs (ROM hoists row+1 into r8, struct base in ip, 4-word frame) */
#include "global.h"

struct Ent {
    u16 f;
    u8 b2;
    u8 b3;
};

struct Map {
    s32 head;
    u8 pad[0x4008];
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
    s32 rows;
    u32 off;
    u16 idx;
    struct Ent *e;

    idx = ((struct Map *)gUnk_0807820C)->l1[p[1] * 0x40 + p[0]];
    if (idx == 0)
        return;
    off = (u16)(idx - 1) << 2;
    e = (struct Ent *)((u8 *)gUnk_0807820C + off + 0xC);
    pos[0] = e->b2 & 0x7F;
    pos[1] = e->b3;
    if (e->f & 0x8000) {
        u32 id = (((e->f & 0x7FFF) - 1) << 16 & 0x7F0000) >> 16;
        s32 cols = sub_08040D94(id);
        s32 r;

        rows = sub_08040DCC(id);
        sub_08039B64(id);
        for (r = 0; r < rows; r++) {
            s32 i = (r + pos[1]) * 0x40 + pos[0];
            s32 c;

            for (c = 0; c < cols; c++, i++) {
                s32 y = r + pos[1];
                s32 x = c + pos[0];

                gUnk_0807820C->l1[i] = 0;
                gUnk_0807820C->l2[((y >> 5) * 0x20 + (y & 0x1F)) * 0x20 + (x >> 5) * 0x400 + (x & 0x1F)] = gUnk_03000E60;
            }
        }
    } else {
        sub_080020A4(pos, gUnk_08078210->obj[e->f - 1]);
    }
    e = (struct Ent *)((u8 *)gUnk_0807820C + off + 0xC);
    e->f = 0;
    e->b2 &= 0x80;
    e = (struct Ent *)((u8 *)gUnk_0807820C + off + 0xC);
    e->b3 = 0;
}
