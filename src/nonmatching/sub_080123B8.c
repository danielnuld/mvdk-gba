/* NONMATCHING: the two animation-timer blocks: ROM reloads the s8 index with movs/ldrsb [r1,r0] and compares with blt #0x12; we forward the stored value (lsls/asrs, cmp #0x11, ble). Everything else matches */
#include "global.h"

struct Frame {
    u8 x00;
    u8 dur;
    u8 pad_02[0x22];
};

extern u8 gUnk_03000C28;
extern u8 gUnk_03000064;
extern u8 gUnk_0300005B;
extern u8 gUnk_0300005D;
extern u8 gUnk_03000062;
extern u8 gUnk_03000063;
extern u8 gUnk_03000058;
extern u8 gUnk_0300005E;
extern u8 gUnk_0300005F;
extern u8 gUnk_03000060;
extern u8 gUnk_03000061;
extern s32 *gUnk_0807CA94;
extern struct Frame gUnk_085FEFE4[];
extern struct Frame gUnk_08617030[];

void sub_080331FC(void);
void sub_08029C20(void);
void sub_0801B310(void);
void sub_08011768(void);
void sub_08011CB4(void);
void sub_08011F60(void);
void sub_08012230(void);
void sub_08038130(u32);
s32 sub_08038228(u32);
void sub_08071990(u32, u32, u32, u32, u32, u32, u32);

void sub_080123B8(void)
{
    u8 old;
    u8 *f;
    s32 r;

    sub_080331FC();
    sub_08029C20();
    if (gUnk_03000C28 == 0)
        sub_0801B310();
    if (gUnk_03000064 > 0x14) {
        switch (gUnk_0300005B) {
        case 0:
            sub_08011768();
            break;
        case 1:
            sub_08011CB4();
            break;
        case 2:
            sub_08011F60();
            break;
        case 3:
            sub_08012230();
            break;
        }
    }
    f = &gUnk_0300005D;
    old = *f;
    sub_08038130(0);
    if (gUnk_03000C28 == 0) {
        r = sub_08038228(0);
        if (r != 0 || (r = *gUnk_0807CA94) != 0)
            r = 1;
        *f = r;
        if (gUnk_03000062 != 0)
            gUnk_0300005D = 1;
    }
    if (old != gUnk_0300005D) {
        if (gUnk_0300005D != 0) {
            if (gUnk_03000063 == 0 && *gUnk_0807CA94 == 0)
                gUnk_03000058 = 3;
            gUnk_03000063 = 1;
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
        } else {
            sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
            if (gUnk_03000058 == 3)
                gUnk_03000058--;
        }
    }
    if (gUnk_03000064 <= 0x14)
        gUnk_03000064++;
    {
        s8 *idx = (s8 *)&gUnk_0300005E;
        s8 *cnt = (s8 *)&gUnk_0300005F;
        struct Frame *t = gUnk_085FEFE4;

        (*cnt)--;
        if (*cnt <= 0) {
            gUnk_0300005E++;
            if (*idx >= 0x12)
                *idx = 0;
            *cnt = t[*idx].dur;
        }
    }
    {
        s8 *idx = (s8 *)&gUnk_03000060;
        s8 *cnt = (s8 *)&gUnk_03000061;
        struct Frame *t = gUnk_08617030;

        (*cnt)--;
        if (*cnt <= 0) {
            gUnk_03000060++;
            if (*idx >= 2)
                *idx = 0;
            *cnt = t[*idx].dur;
        }
    }
}
