#include "global.h"

extern s32 gUnk_030009C0;
extern s32 gUnk_030009C4;
extern s32 gUnk_03000B70;
extern s32 gUnk_03000020;
extern s32 gUnk_03000024;
extern void (*gUnk_0807823C[])(void);
extern u32 gUnk_0807846C[];
extern u32 gUnk_08078354[];
extern void (*gUnk_080782C8[])(void);
extern void (*gUnk_080783E0[])(void);

void sub_0801500C(u32);
void sub_08033EA0(u32);
void sub_08033EE0(void);

void sub_08006FF0(void)
{
    gUnk_030009C0 = gUnk_030009C4;
    gUnk_03000B70 = 0;
    for (;;) {
        gUnk_03000020 = gUnk_030009C0;
        if (gUnk_0807823C[gUnk_030009C0] != 0)
            gUnk_0807823C[gUnk_030009C0]();
        if (gUnk_030009C0 == 0x13 || gUnk_030009C0 == 0xf) {
            gUnk_030009C0 = 0xd;
            gUnk_03000020 = 0xd;
            gUnk_030009C4 = 0xd;
        } else if (gUnk_030009C0 == 6) {
            gUnk_030009C0 = 5;
            gUnk_03000020 = 5;
            gUnk_030009C4 = 5;
        }
        sub_0801500C(gUnk_0807846C[gUnk_03000020]);
        sub_08033EA0(gUnk_08078354[gUnk_03000020]);
        if (gUnk_030009C4 == gUnk_03000020 && gUnk_03000024 == 0) {
            while (1) {
                if (gUnk_080782C8[gUnk_03000020] != 0)
                    gUnk_080782C8[gUnk_03000020]();
                sub_08033EE0();
                if (gUnk_030009C4 != gUnk_03000020 || gUnk_03000024 != 0)
                    break;
            }
        }
        gUnk_03000024 = 0;
        if (gUnk_080783E0[gUnk_03000020] != 0)
            gUnk_080783E0[gUnk_03000020]();
        gUnk_030009C0 = gUnk_030009C4;
    }
}
