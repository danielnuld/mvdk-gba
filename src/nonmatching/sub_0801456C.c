/* NONMATCHING: registers only: hoisted constants (1, tbl 0x08078820, tile table) get different high registers than the ROM */
#include "global.h"

struct Slot {
    s16 x;
    s16 y;
    u8 pad[0x14];
};

extern u8 gUnk_0300005D;
extern struct Slot gUnk_08078820[];
extern struct Slot gUnk_08078868[];
extern u8 gUnk_08078850[];
extern u16 gUnk_03000054[];
extern u8 gUnk_03000066[];

void sub_080137A0(void *f, u16 tile, u8 idx, s32 pal, u8 flip, s16 x, s16 y);

void sub_0801456C(void)
{
    s16 i;
    s16 v;

    if (gUnk_0300005D != 0) {
        for (i = 0; i < 3; i++) {
            if (gUnk_03000066[i] != 0) {
                v = gUnk_03000066[i] - 1;
                if (v == 2) {
                    sub_080137A0(gUnk_08078850, gUnk_03000054[0], 0, 3, 0, gUnk_08078868[i].x, gUnk_08078820[i].y);
                    sub_080137A0(gUnk_08078850, gUnk_03000054[0], 0, 3, 1, gUnk_08078868[i].x + 0x10, gUnk_08078820[i].y);
                } else {
                    sub_080137A0(&gUnk_08078820[v], gUnk_03000054[1], 0, (s8)(v ^ 1), 0, gUnk_08078868[i].x, gUnk_08078820[i].y);
                    sub_080137A0(&gUnk_08078820[v], gUnk_03000054[1], 0, (s8)(v ^ 1), 1, gUnk_08078868[i].x + 0x10, gUnk_08078820[i].y);
                }
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            if (gUnk_03000066[i] != 0) {
                v = gUnk_03000066[i] - 1;
                if (v == 2) {
                    sub_080137A0(gUnk_08078850, gUnk_03000054[0], 0, 3, 0, gUnk_08078820[i].x, gUnk_08078820[i].y);
                    sub_080137A0(gUnk_08078850, gUnk_03000054[0], 0, 3, 1, gUnk_08078820[i].x + 0x10, gUnk_08078820[i].y);
                } else {
                    sub_080137A0(&gUnk_08078820[v], gUnk_03000054[1], 0, (s8)(v ^ 1), 0, gUnk_08078820[i].x, gUnk_08078820[i].y);
                    sub_080137A0(&gUnk_08078820[v], gUnk_03000054[1], 0, (s8)(v ^ 1), 1, gUnk_08078820[i].x + 0x10, gUnk_08078820[i].y);
                }
            }
        }
    }
}
