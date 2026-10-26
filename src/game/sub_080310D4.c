#include "global.h"

struct Pal {
    u16 x00[8];
    u16 x10[3];
    u16 x16[3];
    u32 x1C;
};

struct Cmd {
    u8 pad_00[4];
    u8 x04;
    u8 pad_05[6];
    u8 x0B;
    u8 x0C;
    u8 x0D;
};

extern struct Pal gUnk_03000210[];

u16 *sub_080064A0(void *p);

void sub_080310D4(struct Cmd *c, s32 d)
{
    struct Pal *t;
    u16 *q;
    u16 *dst;
    u16 *b;
    if (c->x0B > 2)
        return;
    t = &gUnk_03000210[c->x0B];
    switch (c->x04) {
    case 0x42: {
        s32 n = c->x0C;
        if (n > 3)
            return;
        if (n == 0)
            t->x1C = c->x0D;
        q = sub_080064A0(c);
        dst = (u16 *)((u8 *)t + n * 4);
        *dst = *q;
        c = (struct Cmd *)((u8 *)c + d);
        q = sub_080064A0(c);
        b = t->x00 + 1;
        b += n * 2;
        *b = *q;
        break;
    }
    case 0x43:
        if (c->x0C > 2)
            return;
        {
            q = sub_080064A0(c);
            {
                s32 i = c->x0C * 2;
                u8 *p = (u8 *)t->x10;

                dst = (u16 *)(p + i);
            }
            *dst = *q;
        }
        break;
    case 0x4C:
        if (c->x0C > 2)
            return;
        {
            q = sub_080064A0(c);
            {
                s32 i = c->x0C * 2;
                u8 *p = (u8 *)t->x16;

                dst = (u16 *)(p + i);
            }
            *dst = *q;
        }
        break;
    }
}
