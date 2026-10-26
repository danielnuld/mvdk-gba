/* NONMATCHING: case 0 tail (08071990/080070E8/08072118) is not cross-jumped with the B-button branch; everything else matches */
#include "global.h"

struct Unk90 {
    u8 pad0[0x12];
    s16 x12;
    u8 pad14[0xC];
    u32 x20;
};

extern u8 gUnk_03000BEC;
extern u16 gUnk_030000B6;
extern s8 gUnk_03000BF4;
extern s8 gUnk_03000B80;
extern u8 gUnk_030000B4;
extern u16 gKeysPressed;
extern u16 gKeysHeld;
extern s8 gUnk_03000BB4;
extern s8 gUnk_03000BBC;
extern u32 gUnk_030019A0;
extern struct Unk90 gUnk_03000B90;
extern u32 gUnk_03000BD0;
extern s8 gUnk_03000B74;
extern s8 gUnk_03000B58;

void sub_080070E8(s32, s32);
void sub_08071990(s32, s32, s32, s32, s32, s32, s32);
void sub_080720AC(void);
void sub_08014A58(s32);
void sub_0800F010(void);
s32 sub_0800FE2C(s32, s32, s32, u32 *);
void sub_08072118(void);

s8 sub_0801BAD8(void)
{
    u32 out;

    if (gUnk_03000BEC != 0) {
        if (gUnk_030000B6 > 0x3C) {
            if (gUnk_03000BF4 == 0)
                sub_080070E8(0xE, 0);
            else if ((u8)(gUnk_03000B80 - 2) <= 1)
                sub_080070E8(9, 1);
            else
                sub_080070E8(8, 1);
        }
        gUnk_030000B6++;
        return gUnk_030000B4;
    }
    if (gKeysPressed & 0x40) {
        sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
        if (gUnk_030000B4 != 0)
            gUnk_030000B4--;
        else
            gUnk_030000B4 = 2;
    }
    if (gKeysPressed & 0x80) {
        sub_08071990(0xB2, 8, 0x10, 0x40, 0, 0x80, 0);
        if (gUnk_030000B4 <= 1)
            gUnk_030000B4++;
        else
            gUnk_030000B4 = 0;
    }
    if (gKeysPressed & 9) {
        switch (gUnk_030000B4) {
        case 0:
            sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_080070E8(0x13, 0);
            sub_08072118();
            break;
        case 1:
            if (gUnk_03000BB4 != 0) {
                sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
                sub_080720AC();
                sub_080070E8(0xE, 0);
                break;
            }
            sub_08071990(0x72, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_08014A58(-1);
            if (gUnk_03000BBC > 0) {
                sub_0800F010();
                gUnk_03000BEC = 1;
                gUnk_030000B6 = 0;
                gUnk_03000BF4 = 0;
            } else {
                { u32 *f = &gUnk_030019A0; u32 a = gUnk_03000B90.x20 & 0xF; u32 m = (gUnk_03000B90.x12 << 8) | 0x10000000; *f |= a | m; }
                sub_080070E8(0x14, 1);
                gUnk_03000BD0 = 1;
            }
            gUnk_030019A0 |= 0x10000000;
            sub_080720AC();
            break;
        case 2: {
            s32 v = gUnk_03000B74;
            s32 r;
            u32 *f = &gUnk_030019A0;
            u32 k = gUnk_03000B90.x20;

            { u32 a = k & 0xF; u32 m = (gUnk_03000B90.x12 << 8) | 0x10000000; *f |= a | m; }
            if (gUnk_03000B80 == 0) {
                v >>= 1;
                if (k & 2)
                    v = 7;
            }
            r = sub_0800FE2C(gUnk_03000B80, gUnk_03000B58, v, &out);
            if (r != 0 || gUnk_03000BB4 == 1) {
                sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
                if ((u8)(gUnk_03000B80 - 2) <= 1)
                    sub_080070E8(9, 1);
                else
                    sub_080070E8(8, 1);
            } else {
                sub_08071990(0x72, 8, 0x10, 0x40, 0, 0x80, 0);
                sub_08014A58(-1);
                if (gUnk_03000BBC > 0) {
                    sub_0800F010();
                    gUnk_03000BEC = 1;
                    gUnk_030000B6 = r;
                    gUnk_03000BF4 = 1;
                } else {
                    { u32 *f = &gUnk_030019A0; u32 a = gUnk_03000B90.x20 & 0xF; u32 m = (gUnk_03000B90.x12 << 8) | 0x10000000; *f |= a | m; }
                    sub_080070E8(0x14, 1);
                    gUnk_03000BD0 = 1;
                }
            }
            sub_080720AC();
            break;
        }
        }
    } else if (gKeysPressed & 2) {
        if (!(gKeysHeld & 9)) {
            sub_08071990(0x16, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_080070E8(0x13, 0);
            sub_08072118();
        }
    }
    return gUnk_030000B4;
}
