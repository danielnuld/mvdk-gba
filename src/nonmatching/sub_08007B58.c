/* NONMATCHING: layout now matches (0x15 call block before the f&8 body, ldrb+ldrsb of B80). Left: ROM keeps both "bl sub_0802D468; movs r0,#0x1e; b call" tails of the c==4/c==5 arms (ours cross-jumps them), and registers: f in r2 (ours r3), &gUnk_030019A0 in r4/r3 (ours r5)
 * Round 7: arms calling sub_080070E8(0x1e, 1) directly then goto end (one or both): the two sub_0802D468 tails still cross-jump (63-65 lines). */
#include "global.h"

struct S90 {
    u8 pad[0xc];
    void (*x0C)(void);
    s16 x10;
    s16 x12;
    u8 pad2[0xc];
    u32 x20;
};

extern u16 gKeysPressed;
extern u16 gKeysHeld;
extern u32 gUnk_03001A1C;
extern u8 gUnk_03001A00;
extern u32 gUnk_03000038;
extern u32 gUnk_03000034;
extern u32 gUnk_0300003C;
extern s32 gUnk_0300002C;
extern u8 gUnk_03000B68;
extern struct S90 gUnk_03000B90;
extern u8 gUnk_03000B74;
extern u16 gUnk_030009D8;
extern s8 gUnk_03000B80;
extern s8 gUnk_03000B58;
extern u32 gUnk_030019A0;
extern u8 gUnk_03000BD0;
extern s8 gUnk_03000BBC;
extern u8 gUnk_03001A30[];
extern s8 gUnk_03000BB4;
extern s32 gUnk_03000BB8;
extern s32 gUnk_03000B6C;
extern s32 gUnk_03000B48;
extern s32 gUnk_03000B4C;
extern s32 gUnk_03000B44;
extern s32 gUnk_03000B54;
extern u8 gUnk_030009E4[];
extern u8 gUnk_030009D0;
extern u8 gUnk_030009E8;
extern u8 gUnk_03000B5C;
extern u32 gUnk_03001938;

void sub_08029C20();
void sub_080331FC();
void sub_08038414();
void sub_08039C44();
void sub_08007544();
s32 sub_080148F0();
void sub_080148A4();
void sub_080070E8();
void sub_080149F8();
void sub_08010534();
void sub_08010BE0();
void sub_0802D468();
void CpuSet();
void sub_0802C540();
void sub_0802C9D8();
void sub_0802BAA0();
void sub_0802CF78();
void sub_08030F50();
void sub_080315A4();
void sub_08031C1C();
void sub_0802BEA4();
void sub_0802BE50();
void sub_0801B310();
void sub_08071C24();
void sub_08071990();

void sub_08007B58(void)
{
    u32 flag;
    u32 cur, prev, x;
    s32 c;
    u32 a;
    struct S90 *p;
    u32 f;
    u32 v;
    u32 *q;
    u8 m;

    sub_08029C20();
    sub_080331FC();
    sub_08038414(gKeysPressed, gKeysHeld);
    sub_08039C44();
    flag = 0;
    cur = gUnk_03001A1C;
    if ((0x1B08 & cur) == 0)
        flag = 1;
    gUnk_03001A00 = flag;
    gUnk_03000038 = (gUnk_03000034 ^ cur) & cur;
    gUnk_0300003C = (gUnk_03000034 ^ cur) & gUnk_03000034;
    c = gUnk_0300002C;
    if (c < 0) {
        sub_08007544();
        goto end;
    }
    if (c > 0) {
        gUnk_0300002C = c - 1;
        goto end;
    }
    if ((gUnk_03000B68 & 2) && (gUnk_03000B90.x20 & 4) == 0) {
        gUnk_03000B74++;
        a = 0xc;
        goto call;
    }
    p = &gUnk_03000B90;
    f = p->x20;
    if ((f & 2) != 0) {
        gUnk_030009D8++;
        if (gUnk_030009D8 > 0x3c) {
            if (gUnk_03000B80 == 0) {
                if (gUnk_03000B58 == 5 && sub_080148F0(2) == 0)
                    sub_080148A4(2, 1);
            } else if (gUnk_03000B80 == 1) {
                if (gUnk_03000B58 == 5 && sub_080148F0(0x10) == 0)
                    sub_080148A4(0x10, 1);
            }
            sub_080070E8(0x14, 1);
            q = &gUnk_030019A0;
            f = gUnk_03000B90.x20;
            a = f & 0xf;
            v = (gUnk_03000B90.x12 << 8) | 0x10000000;
            *q |= a | v;
            gUnk_03000B74++;
            gUnk_03000BD0 = 0;
            if (f & 4) {
                if (gUnk_03000B58 > 4)
                    gUnk_03000B58 = 0;
                else
                    gUnk_03000B58++;
                gUnk_03000B74 = 0;
            }
        }
        goto end;
    }
    if ((f & 1) != 0) {
        sub_080070E8(0x15, 1);
        q = &gUnk_030019A0;
        a = p->x20 & 0xf;
        v = (p->x12 << 8) | 0x10000000;
        *q |= a | v;
        gUnk_03000B74++;
        gUnk_03000BD0 = 0;
        goto end;
    }
    m = gUnk_03000B80;
    if (gUnk_03000B80 == 4) {
        sub_080149F8(gUnk_03000BBC);
        sub_08010534(p->x12, p->x10, gUnk_03001A30);
        sub_08010BE0(p->x12, p->x10);
        if (sub_080148F0(8) == 0)
            sub_080148A4(8, 1);
        if (sub_080148F0(4) == 0)
            sub_080148A4(4, 1);
        gUnk_03000B80 = 1;
        gUnk_03000B58 = gUnk_03000B74 = 0;
        gUnk_03000BD0 = 0;
        sub_0802D468(3, 0x3e, 1, 8);
        a = 0x1e;
        goto call;
    } else if (gUnk_03000B80 == 5) {
        sub_080149F8(gUnk_03000BBC);
        sub_08010BE0(p->x12, p->x10);
        sub_08010534(p->x12, p->x10, gUnk_03001A30);
        if (sub_080148F0(0x20) == 0)
            sub_080148A4(0x20, 1);
        if (sub_080148F0(0x40) == 0)
            sub_080148A4(0x40, 1);
        gUnk_03000B80 = 0;
        gUnk_03000B58 = gUnk_03000B74 = 0;
        gUnk_03000BD0 = 1;
        sub_0802D468(3, 0x2e, 1, 6);
        a = 0x1e;
        goto call;
    } else {
        if (gUnk_03000B80 == 1) {
            gUnk_03000B74++;
            gUnk_03000BD0 = 0;
            if (f & 4) {
                if (gUnk_03000B58 > 4)
                    gUnk_03000B58 = 0;
                else
                    gUnk_03000B58++;
                gUnk_03000B74 = 0;
                a = 0x14;
                goto call;
            }
            a = 0x15;
            goto call;
        } else if ((u8)(m - 2) <= 1 || gUnk_03000BB4 != 0) {
            a = 0x15;
        call:
            sub_080070E8(a, 1);
        } else {
            if (f & 8) {
                if ((f & 0x14) == 0x14) {
                    sub_080070E8(0x14, 1);
                    gUnk_03000B74++;
                } else {
                    sub_080070E8(0x15, 1);
                    gUnk_03000B74++;
                    gUnk_03000BD0 = 0;
                    if (gUnk_03000B90.x20 & 4) {
                        gUnk_03000B58++;
                        gUnk_03000B74 = 0;
                    }
                }
            } else {
                gUnk_03000B74++;
                gUnk_03000BD0 = 0;
                if (f & 4) {
                    gUnk_03000B58++;
                    gUnk_03000B74 = 0;
                }
                gUnk_03000BB8 = gUnk_03000B6C;
                gUnk_03000B48 = gUnk_03000B4C;
                gUnk_03000B6C = 0;
                gUnk_03000B44 = gUnk_03000B54;
                CpuSet(gUnk_03001A30, gUnk_030009E4, 2);
                sub_080070E8(0xc, 1);
            }
        }
    }
end:
    gUnk_03000034 = gUnk_03001A1C;
    if (gUnk_03001A00 != 0) {
        sub_0802C540();
        if (gUnk_030009D0 & 0x18)
            sub_0802C9D8();
        sub_0802BAA0();
        sub_0802CF78();
        sub_08030F50();
        if (gUnk_030009E8 != 0)
            sub_080315A4();
    }
    sub_08031C1C();
    gUnk_03000B90.x0C();
    if (gUnk_03000B90.x12 == 2)
        sub_0802BEA4(gUnk_03001A00);
    else if (flag != 0)
        sub_0802BE50();
    if (gUnk_03001A00 != 0)
        sub_0801B310();
    if (gUnk_0300002C < 0) {
        if (gKeysPressed == 8 && gUnk_03000B54 > 0 && gUnk_03000B5C == 0 && (gUnk_03001A1C & 0x2000) != 0
            && (gUnk_030019A0 & 0x20000000) == 0) {
            sub_080070E8(0x10, 0);
            sub_08071C24();
            sub_08071990(0x18, 8, 0x10, 0x40, 0, 0x80, 0);
        }
        if ((gUnk_03001A1C & 0x800) == 0 && (gUnk_03001938 & 1) == 0 && (0x50FE & gUnk_03001938) != 0) {
            gUnk_03001938 = gUnk_03001938 | 1;
            sub_080070E8(0x11, 0);
            sub_08071C24();
            sub_08071990(0x18, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    }
}
