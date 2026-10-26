/* NONMATCHING: one register copy: ROM copies &gUnk_0300028C into r4 between the two loads and the cmp at entry; ours copies it after the second load */
#include "global.h"

struct Unk08031EE8 {
    u32 x00;
    u8 pad_04[0x48];
    u8 x4C[12];
    u8 x58[12];
    u8 pad_64[4];
    u8 x68[1];
};

extern s32 gUnk_0300028C;
extern s32 gUnk_03000288;
extern u8 gUnk_03000290;
extern s32 gUnk_03000294;
extern s32 *gUnk_03000298;
extern s32 gUnk_0807DC9C[];
extern struct Unk08031EE8 *gUnk_0807CA94;

void sub_080331FC(void);
void sub_08029C20(void);
s32 __errno(void);
void sub_080070E8(u32 a, u32 b);
void sub_0802A430(u32, void *, u32);
s32 sub_0802F12C(void *);
void sub_0802EEC8(s32 id);
s32 sub_08031C54(s32 *a, s32 *b);
void sub_0802EE54(void);
u32 sub_0802A290(s32 a, s32 b, s32 c);
void sub_0802ECC8(void);
void CpuSet(const void *src, void *dst, u32 control);

void sub_08031EE8(void)
{
    s32 *a;
    s32 v;
    s32 w;
    void *dst;
    u32 size;
    u32 mask;
    s32 i;

    sub_080331FC();
    sub_08029C20();
    if (__errno() == 0) {
        sub_080070E8(0x19, 0);
        return;
    }
    v = gUnk_0300028C;
    w = gUnk_03000288;
    a = &gUnk_0300028C;
    if (v != w) {
        gUnk_03000288 = v;
    }
    switch (gUnk_03000288) {
    case 0:
        if (gUnk_03000290 == 0) {
            dst = gUnk_0807CA94;
            size = 0x68;
        } else {
            dst = (u8 *)gUnk_0807CA94 + (gUnk_03000290 * 0xC00 - 0xB98);
            size = 0xC00;
        }
        sub_0802A430(gUnk_03000290 + 2, dst, size);
        gUnk_03000290++;
        if (gUnk_03000290 > 0xC) {
            gUnk_03000290 = 0;
            if (gUnk_0807CA94->x00 > 0xC) {
                gUnk_0300028C = 1;
                gUnk_03000298 = gUnk_0807DC9C;
            } else {
                mask = 0;
                for (i = 0; (u32)i < gUnk_0807CA94->x00; i++) {
                    if (sub_0802F12C((u8 *)gUnk_0807CA94 + 0x68 + gUnk_0807CA94->x58[i] * 0xC00) == 0) {
                        mask |= 1 << gUnk_0807CA94->x4C[i];
                    }
                }
                if (mask == 0) {
                    gUnk_0300028C = 2;
                } else {
                    for (i = 0; i < 12; i++) {
                        if (mask & (1 << i)) {
                            sub_0802EEC8(i);
                        }
                    }
                    gUnk_0300028C = 1;
                    gUnk_03000298 = gUnk_0807DC9C;
                }
            }
        }
        break;
    case 1:
        *a = sub_08031C54(&gUnk_03000294, gUnk_03000298);
        if (*a == -1) {
            *a = gUnk_03000288;
        }
        break;
    case 2:
        sub_0802EE54();
        sub_080070E8(0x19, 0);
        break;
    case 3: {
        u16 z;
        u16 *zp = &z;
        *zp = 0;
        CpuSet(zp, gUnk_0807CA94, 0x01004834);
        gUnk_0300028C = 4;
        break;
    }
    case 4:
        sub_0802A290(2, (s32)gUnk_0807CA94, 0x68);
        gUnk_0300028C = 5;
        break;
    case 5:
        if (sub_0802A290(-1, 0, -1) != 0) {
            gUnk_0300028C = 0;
        }
        break;
    }
    sub_0802ECC8();
}
