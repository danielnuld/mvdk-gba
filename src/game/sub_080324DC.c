#include "global.h"

struct Pair {
    u32 x00;
    u32 x04;
};

struct Unk0300029C {
    u8 pad_00[0x1000];
    u32 state;
    u32 x1004;
    struct Pair *x1008;
};

extern struct Unk0300029C *gUnk_0300029C;
extern struct Pair gUnk_0807DD1C[];
extern u8 gUnk_03000B50;
extern u32 *gUnk_080788FC;
extern u8 *gUnk_0807CA94;
extern u16 gKeysPressed;

void sub_080331FC(void);
u32 sub_08029FD0(void);
u32 sub_0802A464(void);
u32 sub_0802A0A8(void);
s32 sub_08031E04(void);
void sub_080070E8(u32 a, u32 b);
void sub_0807220C(u32 a);
void sub_08011428(u32 a);
void sub_0802A164(void);
void sub_0802F1D4(void);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void CpuSet(const void *src, void *dst, u32 control);

void sub_080324DC(void)
{
    u32 r;
    u16 z1;
    u16 z2;
    u16 *zp;

    sub_080331FC();
    switch (gUnk_0300029C->state) {
    case 0:
        if (sub_08029FD0() == 0) {
            gUnk_0300029C->state = 8;
            gUnk_0300029C->x1008 = gUnk_0807DD1C;
        } else {
            r = sub_0802A464();
            if (r == 1) {
                gUnk_0300029C->state = 6;
            } else if (r == -1) {
                gUnk_0300029C->state = 8;
            {
                struct Pair **pp = &gUnk_0300029C->x1008;
                struct Pair *t = gUnk_0807DD1C;
                *pp = t + 1;
            }
            } else {
                gUnk_0300029C->state = 1;
            }
        }
        break;
    case 1:
        if (sub_0802A0A8() == 0) {
            gUnk_0300029C->state = 8;
            {
                struct Pair **pp = &gUnk_0300029C->x1008;
                struct Pair *t = gUnk_0807DD1C;
                *pp = t + 1;
            }
        } else {
            gUnk_0300029C->state = 2;
            gUnk_03000B50 = 1;
        }
        break;
    case 2:
        if (sub_08031E04() == 0) {
            gUnk_0300029C->state = 8;
            {
                struct Pair **pp = &gUnk_0300029C->x1008;
                struct Pair *t = gUnk_0807DD1C;
                *pp = t + 2;
            }
        } else {
            gUnk_0300029C->state = 3;
        }
        break;
    case 3:
        sub_080070E8(0, 0);
        sub_0807220C((*gUnk_080788FC << 26) >> 31);
        break;
    case 4:
        sub_08011428(1);
        sub_0802A164();
        gUnk_0300029C->state = 2;
        break;
    case 5:
        sub_0802F1D4();
        gUnk_0300029C->state = 3;
        break;
    case 6:
        sub_08011428(1);
        *(&z1) = 0;
        CpuSet(&z1, gUnk_0807CA94, 0x01000034);
        sub_0802A164();
        sub_0802F1D4();
        gUnk_0300029C->state = 1;
        break;
    case 7:
        sub_08011428(1);
        gUnk_03000B50 = 2;
        zp = &z2;
        *zp = 0;
        CpuSet(zp, gUnk_0807CA94, 0x01000034);
        gUnk_0300029C->state = 3;
        break;
    case 8:
        if (gKeysPressed & 0xB) {
            sub_08071990(0x23, 8, 0x10, 0x40, 0, 0x80, 0);
            gUnk_0300029C->state = gUnk_0300029C->x1008->x04;
            gUnk_0300029C->x1008 = 0;
        }
        break;
    }
}
