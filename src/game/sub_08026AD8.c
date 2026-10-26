#include "global.h"

struct Rec {
    u8 x0;
    u8 x1;
    u8 pad[0x22];
};

struct Frame {
    u8 x0;
    u8 pad[7];
};

struct Sel {
    u8 pad0[0x17];
    u8 x17;
    u8 pad18[0xC];
    u16 x24;
    u16 x26;
    u16 x28;
};

struct Anim {
    u8 pad0[0x128];
    u16 *p[8];
};

struct Gfx {
    u8 pad0[0x44];
    u32 x44;
};

struct Pair {
    s32 a;
    s32 b;
};

extern struct Sel *gUnk_030000F4;
extern u8 *gUnk_030000E8;
extern struct Frame *gUnk_030000F8;
extern struct Anim *gUnk_030000E4;
extern struct Gfx gUnk_0886022C;
extern s8 gUnk_03000BBC;
extern u32 gUnk_03000C10;
extern u32 gUnk_03000C08;
extern u32 gUnk_080798E8[];
extern u32 gUnk_08079938[];
extern struct Rec gUnk_0811C010[];
extern struct Rec gUnk_0811F5F4[];

void sub_080064D4(struct Pair *p, u16 *src, u32 dst, u32 n);
void sub_080065F4(struct Pair *p, u32 w, u32 h, u32 base, u32 unused, u32 val);
void sub_08014A58(s32 a);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

#define CAT gUnk_030000F8[gUnk_030000E8[2]].x0
#define WIN_A ((u8)(CAT - 1) < 2 || CAT == 4 || CAT == 5)

void sub_08026AD8(void)
{
    struct Pair s;

    if (WIN_A) {
        if (gUnk_030000E8[0xA] <= 10) {
            if (gUnk_030000E8[0xB] == 0) {
                gUnk_030000E8[0xA]++;
                gUnk_030000E8[0xB] = gUnk_0811C010[gUnk_030000E8[0xA]].x1;
            } else {
                gUnk_030000E8[0xB]--;
            }
        }
    } else if (CAT == 3) {
        if (gUnk_030000E8[0xA] <= 10) {
            if (gUnk_030000E8[0xB] == 0) {
                gUnk_030000E8[0xA]++;
                gUnk_030000E8[0xB] = gUnk_0811F5F4[gUnk_030000E8[0xA]].x1;
            } else {
                gUnk_030000E8[0xB]--;
            }
        }
    }
    if (gUnk_030000F4->x28 == 10) {
        if (WIN_A) {
            s.a = 0xC;
            s.b = 9;
            sub_080064D4(&s, gUnk_030000E4->p[0], gUnk_0886022C.x44, 5);
            sub_08071990(0x34, 8, 0x10, 0x40, 0, 0x80, 0);
        } else {
            s.a = 0xC;
            s.b = 9;
            sub_080064D4(&s, gUnk_030000E4->p[2], gUnk_0886022C.x44, 5);
            sub_08071990(0x50, 8, 0x10, 0x40, 0, 0x80, 0);
        }
    }
    if (gUnk_030000F4->x28 == gUnk_030000F4->x26) {
        if (WIN_A) {
            s.a = 0xC;
            s.b = 9;
            sub_080065F4(&s, gUnk_030000E4->p[0][0], gUnk_030000E4->p[0][1], gUnk_0886022C.x44, 5, 0);
            if (gUnk_03000BBC <= 0x62) {
                sub_08014A58(1);
            }
        } else {
            s.a = 0xC;
            s.b = 9;
            sub_080065F4(&s, gUnk_030000E4->p[2][0], gUnk_030000E4->p[2][1], gUnk_0886022C.x44, 5, 0);
        }
    }
    if (gUnk_030000F4->x28 == 0x37 && (CAT == 2 || CAT == 4 || CAT == 5)) {
        s.a = 0xC;
        s.b = 9;
        sub_080064D4(&s, gUnk_030000E4->p[1], gUnk_0886022C.x44, 5);
        sub_08071990(0x34, 8, 0x10, 0x40, 0, 0x80, 0);
    }
    if (gUnk_030000F4->x28 == 0x52 && (CAT == 2 || CAT == 4 || CAT == 5)) {
        s.a = 0xC;
        s.b = 9;
        sub_080065F4(&s, gUnk_030000E4->p[1][0], gUnk_030000E4->p[1][1], gUnk_0886022C.x44, 5, 0);
        if (gUnk_03000BBC <= 0x62) {
            sub_08014A58(1);
        }
    }
    if (gUnk_030000F4->x28 == 0x64 && (u8)(CAT - 4) < 2) {
        s.a = 0xC;
        s.b = 9;
        sub_080064D4(&s, gUnk_030000E4->p[3], gUnk_0886022C.x44, 5);
        sub_08071990(0x34, 8, 0x10, 0x40, 0, 0x80, 0);
    }
    if (gUnk_030000F4->x28 == 0x7F && (u8)(CAT - 4) < 2) {
        s.a = 0xC;
        s.b = 9;
        sub_080065F4(&s, gUnk_030000E4->p[3][0], gUnk_030000E4->p[3][1], gUnk_0886022C.x44, 5, 0);
        if (gUnk_03000BBC <= 0x62) {
            sub_08014A58(1);
        }
    }
    if (gUnk_030000F4->x28 == 0x91 && CAT == 5) {
        s.a = 0xC;
        s.b = 9;
        sub_080064D4(&s, gUnk_030000E4->p[4], gUnk_0886022C.x44, 5);
        sub_08071990(0x34, 8, 0x10, 0x40, 0, 0x80, 0);
    }
    if (gUnk_030000F4->x28 == 0xAC && CAT == 5) {
        s.a = 0xC;
        s.b = 9;
        sub_080065F4(&s, gUnk_030000E4->p[4][0], gUnk_030000E4->p[4][1], gUnk_0886022C.x44, 5, 0);
        if (gUnk_03000BBC <= 0x62) {
            sub_08014A58(1);
        }
    }
    if (gUnk_030000F4->x28 == 0xBE && CAT == 5) {
        s.a = 0xC;
        s.b = 9;
        sub_080064D4(&s, gUnk_030000E4->p[5], gUnk_0886022C.x44, 5);
        sub_08071990(0x34, 8, 0x10, 0x40, 0, 0x80, 0);
    }
    if (gUnk_030000F4->x28 == 0xCF && CAT == 5) {
        s.a = 0xC;
        s.b = 9;
        sub_080065F4(&s, gUnk_030000E4->p[5][0], gUnk_030000E4->p[5][1], gUnk_0886022C.x44, 5, 0);
        if (gUnk_03000BBC <= 0x62) {
            sub_08014A58(1);
        }
    }
    if (gUnk_030000F4->x28 >= gUnk_030000F4->x24) {
        gUnk_030000F4->x17 = 0x13;
        gUnk_03000C10 = gUnk_080798E8[gUnk_030000F4->x17];
        gUnk_03000C08 = gUnk_08079938[gUnk_030000F4->x17];
        gUnk_030000F4->x28 = 0;
    }
}
