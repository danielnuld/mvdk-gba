#include "global.h"

struct SprSet {
    s16 x;
    s16 y;
    u16 x04;
    u16 x06;
    u16 x08;
    u8 pad_0A[2];
    void *x0C;
    const u8 *x10;
    const u8 *x14;
};

extern struct SprSet gUnk_080A7EB8;
extern struct SprSet gUnk_080A7ED0;
extern struct SprSet gUnk_080A7EE8[];
extern struct SprSet gUnk_080A8008[];
extern struct SprSet gUnk_080A8128[];
extern struct SprSet gUnk_080A8308;
extern struct SprSet gUnk_080A8428;
extern struct SprSet gUnk_080A8548[];
extern u8 gUnk_080A8668[];
extern u16 gUnk_030002E0;
extern u16 gUnk_030002E2;
extern u16 gUnk_030002E4;

u8 sub_08014C6C(void);
u8 sub_08014CD4(void);
void sub_08035CCC(u8, u8, u8, u16);
void sub_08035F4C(struct SprSet *set, u8 idx, u8 pri, s16 x, s16 y);
void sub_080361CC(struct SprSet *set, u16 a, u8 idx, u8 pri, s16 x, s16 y);
void sub_08036084(struct SprSet *set, u8 idx, u8 pri, s16 x, s16 y);

#define DRAW(tbl, i, set, tile)                                                              \
    {                                                                                        \
        sub_08035F4C(&tbl[i], 0, 1, gUnk_080A8548[i].x, gUnk_080A8548[i].y);                 \
        sub_080361CC(set, tile, 0, 1, gUnk_080A8548[i].x, gUnk_080A8548[i].y);               \
    }

void sub_08036858(u8 sel)
{
    u8 n = sub_08014C6C();
    u8 i;

    for (i = 0; i < 6; i++) {
        if (n > i) {
            if (sel == i)
                DRAW(gUnk_080A8008, i, &gUnk_080A8428, gUnk_030002E0)
            else if (i == n - 1)
                DRAW(gUnk_080A8128, i, gUnk_080A8548, gUnk_030002E2)
            else
                DRAW(gUnk_080A8008, i, &gUnk_080A8428, gUnk_030002E0)
        } else {
            if (sel == i)
                DRAW(gUnk_080A8008, i, &gUnk_080A8428, gUnk_030002E0)
            else
                DRAW(gUnk_080A7EE8, i, &gUnk_080A8308, gUnk_030002E4)
        }
        sub_08036084(&gUnk_080A7ED0, i, 1, gUnk_080A8548[i].x + 1, gUnk_080A8548[i].y + 2);
    }
    for (; i < 10; i++) {
        if (n > i) {
            if (sel == i)
                DRAW(gUnk_080A8008, i, &gUnk_080A8428, gUnk_030002E0)
            else if (i == n - 1)
                DRAW(gUnk_080A8128, i, gUnk_080A8548, gUnk_030002E2)
            else
                DRAW(gUnk_080A8008, i, &gUnk_080A8428, gUnk_030002E0)
        } else {
            if (sel == i)
                DRAW(gUnk_080A8008, i, &gUnk_080A8428, gUnk_030002E0)
            else
                DRAW(gUnk_080A7EE8, i, &gUnk_080A8308, gUnk_030002E4)
        }
        sub_08036084(&gUnk_080A7ED0, i, 1, gUnk_080A8548[i].x + 1, gUnk_080A8548[i].y + 2);
    }
    for (; i < 12; i++) {
        if (sub_08014CD4()) {
            if (sel == i)
                DRAW(gUnk_080A8008, i, &gUnk_080A8428, gUnk_030002E0)
            else if (i == n - 1)
                DRAW(gUnk_080A8128, i, gUnk_080A8548, gUnk_030002E2)
            else
                DRAW(gUnk_080A8008, i, &gUnk_080A8428, gUnk_030002E0)
        } else {
            if (sel == i)
                DRAW(gUnk_080A8008, i, &gUnk_080A8428, gUnk_030002E0)
            else
                DRAW(gUnk_080A7EE8, i, &gUnk_080A8308, gUnk_030002E4)
        }
        sub_08036084(&gUnk_080A7ED0, i, 1, gUnk_080A8548[i].x + 1, gUnk_080A8548[i].y + 2);
    }
    if (sel >= n - 1) {
        sub_08035CCC(0x28, 0x39, 2, gUnk_080A8668[sel]);
        sub_08035F4C(&gUnk_080A7EB8, 0, 1, gUnk_080A7EB8.x, gUnk_080A7EB8.y);
    }
}
