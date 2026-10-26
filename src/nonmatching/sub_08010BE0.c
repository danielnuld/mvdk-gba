/* NONMATCHING: register allocation only. ROM: h (pseudo 27, b's copy) in r6 above flag (r7), a in r8, &v1 in sb; ours ranks flag > a > &v1 > h by global-alloc priority (h 5 refs / 80 insns). h must stay s32 (signed bge vs v1) */
#include "global.h"

struct Ctx {
    s8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    u8 pad_04[0x317];
    u8 x31B;
    u8 pad_31C[0x37C - 0x31C];
};

struct Unk03000B90 {
    u8 pad_00[0x20];
    u32 x20;
};

extern struct Ctx *gUnk_08078900;
extern u8 *gUnk_080788F4;
extern u32 *gUnk_080788F8;
extern s8 gUnk_03000BB4;
extern s8 gUnk_03000B80;
extern s8 gUnk_03000B58;
extern u8 gUnk_03000B50;
extern struct Unk03000B90 gUnk_03000B90;

void sub_08014B78(u8 a, s8 *b, s8 *c, s8 *d);
void sub_0800F84C(u8 a);
void sub_0802A164(void);
void sub_0802F1D4(void);

void sub_08010BE0(u8 a, u8 b)
{
    s8 v0;
    s8 v1;
    s8 v2;
    struct Ctx *c = gUnk_08078900 + *gUnk_080788F4;
    u32 flag;
    s32 h = b;

    if (gUnk_03000BB4 != 0) {
        sub_0802F1D4();
        *gUnk_080788F8 |= 1;
        sub_0802A164();
        return;
    }
    *gUnk_080788F8 &= ~1;
    flag = (u8)(c->x31B & 0x80);
    if (flag == 0) {
        s32 mode;

        sub_08014B78(*gUnk_080788F4, &v0, &v1, &v2);
        mode = gUnk_03000B80;
        if (mode == 0) {
            h = b >> 1;
            if (v2 != 0)
                goto end;
            if (a <= v0 && (a != v0 || h < v1))
                goto end;
            if (gUnk_03000B90.x20 & 1) {
                c->x02 = c->x01 = (a << 4) | 6;
            } else if (gUnk_03000B90.x20 & 2) {
                if (gUnk_03000B58 > 5)
                    gUnk_03000B58 = mode;
                c->x01 = (a << 4) | h;
                if (a <= 4)
                    c->x02 = c->x01;
                else
                    c->x02 = h | 0x50;
            } else {
                c->x01 = (a << 4) | h;
                c->x02 = h | (gUnk_03000B58 << 4);
            }
            c->x03 = 0;
        } else if (mode == 1) {
            if (v2 > 1)
                goto end;
            if (a <= v0 && (a != v0 || b < v1))
                goto end;
            if (gUnk_03000B90.x20 & 2) {
                c->x01 = (a << 4) | b;
                if (a > 4)
                    c->x02 = b | 0x50;
                else
                    c->x02 = c->x01;
            } else {
                c->x01 = (a << 4) | h;
                c->x02 = h | (gUnk_03000B58 << 4);
            }
            c->x03 = 1;
        } else if (mode == 4) {
            c->x01 = flag;
            c->x02 = flag;
            c->x03 = 1;
        } else if (mode == 5) {
            c->x01 = 0x55;
            c->x02 = 0x55;
            c->x03 = 1;
        }
    }
end:
    sub_0800F84C(*gUnk_080788F4);
    if (c->x00 <= 0)
        c->x00 = 1;
    if (gUnk_03000B50 == 1)
        sub_0802A164();
}
