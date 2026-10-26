/* NONMATCHING: layout only; ROM tests 'bne L(0x11)' with the arg 7 fall-through and the 0x11 block shared after the pool, we emit beq with 7 after */
#include "global.h"

extern u8 gUnk_030009D4;
extern s32 gUnk_030009C0;
extern u8 gUnk_03000B80;
extern u8 gUnk_030009D0;
extern u8 gUnk_03000028;
extern u8 gUnk_030009E8;
extern u8 gUnk_03000B68;
struct S90 {
    u8 *x00;
    u32 x04;
    u8 pad[8];
    s16 x10;
    u8 pad2[0xe];
    u32 x20;
};
extern struct S90 gUnk_03000B90;
extern s8 gUnk_03000BB4;
extern u8 gUnk_03001BDC;
extern s32 gUnk_03000034;
extern u8 gUnk_03000029;
extern u8 gUnk_03000032;
extern u8 gUnk_03000030;
extern u8 gUnk_03000031;
extern s8 gUnk_03000B58;
extern s8 gUnk_03000B74;

void sub_08007170(void);
void sub_08004634();
s8 sub_08040EE8();
u8 *sub_08040F30();
void sub_08033FAC();
void sub_0802C938();
void sub_080720AC();
void sub_0807204C();
void sub_08033FC8();
void sub_0802919C();

void sub_080072A4(void)
{
    s32 st;
    u8 *o;
    u8 c;

    gUnk_030009D4 = 1;
    sub_08007170();
    st = gUnk_030009C0;
    gUnk_030009C0 = 0xd;
    sub_08004634(1);
    gUnk_030009C0 = st;
    o = sub_08040F30(sub_08040EE8(2));
    if (o == 0)
        o = sub_08040F30(sub_08040EE8(0));
    if ((s8)gUnk_03000B80 == 4)
        sub_08033FAC(0, 0);
    else if ((s8)gUnk_03000B80 == 5)
        sub_08033FAC(0, 0x10);
    else if (o != 0)
        sub_08033FAC((s16)((*(s32 *)(o + 0x20) >> 7) - 0xf0), (s16)((*(s32 *)(o + 0x24) >> 7) - 0xa0));
    if (gUnk_030009D0 & 8)
        sub_0802C938();
    gUnk_03000028 = 0;
    gUnk_030009E8 = 0;
    if ((gUnk_03000B68 & 2) == 0 || (gUnk_03000B90.x20 & 0x20) != 0) {
        if (gUnk_030009C0 != 5) {
            sub_080720AC();
            c = gUnk_03000B80;
            if ((u8)(c - 2) < 2 || gUnk_03000BB4 != 0) {
                gUnk_03001BDC = 1;
                goto L11;
            } else {
                if ((gUnk_03000B90.x20 & 3) == 0 && (s8)c != 4 && (s8)c != 5) {
                    u32 a;
                    if (gUnk_03000B90.x10 > 0)
                        gUnk_03001BDC = 1;
                    if (gUnk_03001BDC != 0) {
                    L11:
                        a = 0x11;
                    } else {
                        a = 7;
                    }
                    sub_0807204C(a, 0x80, 0);
                } else if (gUnk_03000B90.x20 & 1) {
                    sub_0807204C(0x20, 0x80, 1);
                }
            }
            if ((gUnk_03000B90.x20 & 2) != 0 || (s8)gUnk_03000B80 == 4)
                sub_0807204C(0x10, 0x80, 0);
        }
    }
    sub_08033FC8();
    gUnk_03000034 = 0;
    gUnk_03000029 = 0;
    gUnk_03000032 = 0;
    gUnk_03000030 = 0;
    gUnk_03000031 = 0;
    sub_0802919C(gUnk_03000B58, gUnk_03000B74);
}
