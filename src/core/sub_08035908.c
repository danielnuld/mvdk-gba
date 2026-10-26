#include "global.h"

struct Anim {
    u8 x00;
    u8 x01;
    u8 pad[0x22];
};

extern u8 gUnk_03000C28;
extern s8 gUnk_03000B80;
extern u16 gUnk_030002D2;
extern u16 gUnk_03001730[];
extern s8 gUnk_030002E8;
extern s8 gUnk_030002E9;
extern s8 gUnk_030002EA;
extern s8 gUnk_030002EB;
extern s8 gUnk_030002EC;
extern s8 gUnk_030002ED;
extern s8 gUnk_030002EE;
extern s8 gUnk_030002EF;
extern struct Anim gUnk_085E1F2C[];
extern struct Anim gUnk_085E0AC4[];
extern struct Anim gUnk_085C7A78[];

void sub_08029C20(void);
void sub_0801B310(void);
void sub_080331FC(void);
void sub_0803549C(void);
void sub_080356B8(void);

static inline void Step(s8 *idx, s8 *timer, struct Anim *t, s32 n)
{
    if (--*timer <= 0) {
        (*idx)++;
        if (*idx >= n)
            *idx = 0;
        *timer = t[*idx].x01;
    }
}

void sub_08035908(void)
{
    sub_08029C20();
    if (gUnk_03000C28 == 0)
        sub_0801B310();
    sub_080331FC();
    gUnk_030002D2 += 0x50;
    gUnk_03001730[6] = gUnk_030002D2 >> 8;
    if (gUnk_03000B80 == 2)
        sub_0803549C();
    else if (gUnk_03000B80 == 3)
        sub_080356B8();

    Step(&gUnk_030002E8, &gUnk_030002EC, gUnk_085E1F2C, 6);
    Step(&gUnk_030002EB, &gUnk_030002EF, gUnk_085C7A78, 0x12);
    Step(&gUnk_030002E9, &gUnk_030002ED, gUnk_085E0AC4, 2);
    Step(&gUnk_030002EA, &gUnk_030002EE, gUnk_085E0AC4, 2);
}
