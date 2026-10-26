#include "global.h"

struct E {
    u8 type;
    u8 v;
    u8 pad[2];
};
extern u32 gUnk_030009C0;
extern u8 gUnk_03000150;
extern u8 gUnk_03000152;
extern u8 gUnk_03000153;
extern u8 gUnk_03000154;
extern u8 gUnk_03000155;
extern u8 gUnk_03000156;
extern u8 gUnk_03000157;
extern struct E gUnk_0807A974[];
extern u8 gUnk_03000B74;
extern s8 gUnk_03000B58;
void sub_08032788(u32 a, u32 b);
void sub_080720AC(void);

#define ENT (*(k = (s8)gUnk_03000B74 >> 1, m = gUnk_03000B58 * 7, &t[k + m]))

void sub_0802AAE8(void)
{
    struct E *t;
    s32 m, k;
    *(volatile u16 *)0x04000000 |= 0x8000;
    if (gUnk_030009C0 == 0xE) {
        gUnk_03000154 = 4;
        gUnk_03000155 = 2;
        sub_08032788(4, 2);
    } else {
        if (gUnk_030009C0 == 2)
            sub_080720AC();
        t = gUnk_0807A974;
        switch (ENT.type) {
        case 0:
            gUnk_03000156 = gUnk_03000152 = ENT.v;
            gUnk_03000157 = 0x14;
            gUnk_03000153 = 0;
            gUnk_03000154 = 0x1E;
            gUnk_03000155 = 0x14;
            break;
        case 1:
            gUnk_03000156 = 0x1E - ENT.v;
            gUnk_03000157 = 0x14;
            gUnk_03000152 = 0;
            gUnk_03000153 = 0;
            gUnk_03000154 = 0x1E - ENT.v;
            gUnk_03000155 = 0x14;
            break;
        case 2:
            gUnk_03000156 = 0x1E;
            gUnk_03000157 = gUnk_03000153 = ENT.v;
            gUnk_03000152 = 0;
            gUnk_03000154 = 0x1E;
            gUnk_03000155 = 0x14;
            break;
        case 3:
            gUnk_03000156 = 0x1E;
            gUnk_03000157 = 0x14 - ENT.v;
            gUnk_03000152 = 0;
            gUnk_03000153 = 0;
            gUnk_03000154 = 0x1E;
            gUnk_03000155 = 0x14 - ENT.v;
            break;
        }
    }
    gUnk_03000150 = 1;
}
