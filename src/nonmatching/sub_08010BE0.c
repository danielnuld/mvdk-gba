/* NONMATCHING: 214 -> 50 (round 10). do { } while (0) around the x80F8 store and the flag set, `h = b;` as the first
 * statement (ROM: mov r6, sl right at entry), plus a second copy `u32 a2 = a;` used only in the mode-1 else arm (the ROM
 * keeps a in r8 and a spilled copy at sp+4) fix most registers.
 * Left: h (ROM r6) and &v2 (ROM r5) swapped; ours sets a2's r8 copy after the sp+4 store (ROM before); in mode 1 the
 * x20&2 arm and the b < v1 test use h's register where the ROM uses b (sl), and the else arm b where the ROM uses h
 * (`b` written in the else arm: 214). Tried: swapping a/a2 roles (64-68), b/h swaps in the mode-1 arms,
 * &gUnk_08078900[...] for c, declaration orders, greedy do-while on every statement.
 * Round 11: a switch on mode (200); b/h swaps in the mode-1 arms and its b < v1 test: 50 (CSE canonicalises them anyway).
 * Round 12: 50 -> 10 with two empty asms: `asm("" : "+r"(h))` after `h = b;` (CSE no longer canonicalises b/h in the
 * mode-1 arms: 34) and `asm("" :: "r"(h))` after `c->x02 = h | 0x50` (fixes the h/&v2 r6/r5 swap, but h stays live
 * there so that arm no longer reuses r6 for the orrs). Left: that arm, and ours sets a's r8 copy after the sp+4 store.
 * Tried: asm(h) at every other statement (34), do-while(0) on h's sets/uses, v0-v2 orders, a/a2 role swap (28),
 * asm(h) in both tails to keep the cross-jump (56-66). */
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
    struct Ctx *c;
    u32 flag;
    s32 h;
    u32 a2 = a;

    h = b;
    asm("" : "+r"(h));
    c = gUnk_08078900 + *gUnk_080788F4;

    if (gUnk_03000BB4 != 0) {
        sub_0802F1D4();
        *gUnk_080788F8 |= 1;
        sub_0802A164();
        return;
    }
    do { *gUnk_080788F8 &= ~1; } while (0);
    do { flag = (u8)(c->x31B & 0x80); } while (0);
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
                else {
                    c->x02 = h | 0x50;
                    asm("" :: "r"(h));
                }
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
                c->x01 = (a2 << 4) | h;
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
