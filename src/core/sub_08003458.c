#include "player.h"

struct ActList {
    u8 pad_00[0xC];
    u32 xC;
};

struct Tile {
    u8 pad[4];
    u8 type;
};

extern struct Player *gUnk_030019AC;
extern u32 gUnk_03001938;

struct Tile *sub_08002390(s32 *a, s32 *b, s32 *c);

void sub_08003458(s32 left, s32 top, s32 right, s32 bottom)
{
    s32 xs[2];
    s32 buf1[2];
    s32 buf2;
    struct Tile *t;
    s32 st[2];
    s32 en[2];

    st[0] = left >> 8;
    st[1] = top >> 8;
    en[0] = right >> 8;
    en[1] = bottom >> 8;

    if (!(((struct ActList *)gUnk_030019AC->x84)->xC & 0x1000000) && gUnk_030019AC->x32 >= 0) {
        for (xs[1] = st[1]; xs[1] < en[1]; xs[1] += 8) {
            for (xs[0] = st[0]; xs[0] < en[0]; xs[0] += 8) {
                t = sub_08002390(xs, buf1, &buf2);
                if (t != 0) {
                    if ((u8)(t->type - 0x44) > 7) {
                        if (t->type == 0x4F) {
                            gUnk_03001938 |= 0x4000;
                            return;
                        }
                    } else {
                        switch (t->type - 0x44) {
                        case 0:
                            gUnk_03001938 |= 2;
                            return;
                        case 1:
                            gUnk_03001938 |= 4;
                            return;
                        case 2:
                            gUnk_03001938 |= 8;
                            return;
                        case 3:
                            gUnk_03001938 |= 0x10;
                            return;
                        case 4:
                            gUnk_03001938 |= 0x20;
                            return;
                        case 5:
                            gUnk_03001938 |= 0x40;
                            return;
                        case 6:
                            gUnk_03001938 |= 0x80;
                            return;
                        case 7:
                            gUnk_03001938 |= 0x1000;
                            return;
                        }
                    }
                }
            }
        }
    }
    gUnk_03001938 &= 0xFFFFAF00;
}
