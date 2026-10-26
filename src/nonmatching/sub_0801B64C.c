/* NONMATCHING: registers/order only: ROM adds the 0x108 table offset as a shared register constant after the index, keeps BE4 addr in r7 and r8=0; we fold differently */
#include "player.h"

struct Pair {
    u32 a;
    u32 b;
};

struct G {
    u8 pad[0x108];
    u32 t[1];
};

struct Q {
    u8 pad[0x48];
    u32 x48;
};

struct S90 {
    u32 x0;
    u32 x4;
};

extern u8 gUnk_030000AC;
extern u8 gUnk_03000C28;
extern s32 gUnk_030000B0;
extern u32 gUnk_03000BE0;
extern u32 gUnk_030000A4;
extern u8 gUnk_0807956C[];
extern u16 gUnk_03000BE4;
extern struct Q gUnk_0886CFCC;
extern u8 gUnk_08079698[];
extern u16 gUnk_03000BE8;
extern s8 gUnk_03000B64;
struct T4 {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
};

extern struct T4 gUnk_0807954C[];
extern u8 gUnk_03000B80;
extern s8 gUnk_03000B58;
extern struct S90 *gUnk_03000B90;
extern u16 gUnk_030012F8;
extern u8 gUnk_03000BD0;
extern u16 gKeysHeld;

void sub_080331FC(void);
void sub_08029C20(void);
s32 sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_080064D4(struct Pair *, u32, u32, u32);
void sub_08071E14(u32);
void sub_0802D468(u32, u32, u32, u32);
void sub_080070E8(u32, u32);
void sub_0800F744(s32);
void sub_08004428(u32);
s32 sub_080721A8(s32);
u8 sub_08034004(void);
void sub_0801B88C(void);
void sub_08008238(void);


void sub_0801B64C(void)
{
    struct Pair s;
    u32 v;
    s32 b;

    sub_080331FC();
    sub_08029C20();
    if (gUnk_030000AC == 0 && gUnk_03000C28 == 0 && gUnk_030000B0 == -1)
        gUnk_030000B0 = sub_08071990(0xE5, 8, 0x10, 0x40, 0, 0x80, 0);
    if (gUnk_03000BE0 > 5)
        *(u16 *)0x04000000 = 0x1740;
    s.a = 0;
    s.b = 0xD;
    sub_080064D4(&s, *(u32 *)(gUnk_030000A4 + (gUnk_0807956C[gUnk_03000BE4] * 4 + 0x108)),
                 gUnk_0886CFCC.x48, 5);
    s.a = 0x16;
    s.b = 0;
    sub_080064D4(&s, *(u32 *)(gUnk_030000A4 + ((gUnk_08079698[gUnk_03000BE8] + 3) * 4 + 0x108)),
                 gUnk_0886CFCC.x48, 5);
    gUnk_03000BE4 = gUnk_03000BE4 < 299 ? gUnk_03000BE4 + 1 : 0;
    gUnk_03000BE8 = gUnk_03000BE8 < 0xD1 ? gUnk_03000BE8 + 1 : 0;
    if (gUnk_03000BE0 > 0x500) {
        if ((u8)gUnk_03000B64 > 7)
            gUnk_03000B64 = 0;
        sub_08071E14(0xE5);
        if (gUnk_0807954C[gUnk_03000B64].a != 0) {
            sub_0802D468(3, 0x17, 7, 0);
            sub_080070E8(0x1E, 1);
        } else {
            gUnk_03000B80 = 0;
            gUnk_03000B58 = gUnk_0807954C[gUnk_03000B64].b;
            sub_0800F744(gUnk_03000B58);
            sub_08004428(gUnk_03000B90->x4);
            sub_080070E8(2, 1);
            gUnk_030012F8 = 0;
        }
        b = (u8)gUnk_03000B64 + 1;
        gUnk_03000B64 = b;
        v = 0;
        if ((s8)b < 8)
            v = b;
        gUnk_03000B64 = v;
    }
    if (gUnk_03000C28 == 0 && sub_080721A8(gUnk_030000B0) != 0) {
        if (sub_08034004()) {
            if (!(gKeysPressed & 2)) {
                v = gKeysHeld & 2;
                if (v == 0) {
                    sub_08071990(0x23, 8, 0x10, 0x40, v, 0x80, v);
                    sub_080070E8(3, 1);
                    gUnk_03000BD0 = 1;
                }
            }
        }
        sub_0801B88C();
    }
    sub_08008238();
    gUnk_03000BE0 = (gUnk_03000BE0 + 1) & 0xFFFF;
}
