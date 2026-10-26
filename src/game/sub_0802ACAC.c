#include "global.h"

struct Hdr {
    u8 pad[0xC];
    void (*fn)(void);
    u8 pad10[2];
    s16 x12;
};
extern u8 gUnk_03000150;
extern u8 gUnk_03000151;
extern u32 gUnk_030009C0;
extern struct Hdr gUnk_03000B90;
extern u8 gUnk_0300196C;
extern u8 gUnk_030019DC;
extern u8 gUnk_03001B98;
void sub_080072A4(void);
void sub_08040B28(void);
void sub_0802C71C(void);
void sub_080035C0(u32 a, u32 b);
void sub_080070E8(u32 a, u32 b);
void sub_0802BEA4(u8 a);
void sub_0802BE50(void);

void sub_0802ACAC(void)
{
    if (gUnk_03000150 == 2) {
        gUnk_03000151++;
        if (gUnk_03000151 == 0x1E) {
            gUnk_03000150 = 3;
            if (gUnk_030009C0 == 0xE) {
                sub_080072A4();
                sub_08040B28();
                gUnk_03000B90.fn();
                if (gUnk_03000B90.x12 == 2)
                    sub_0802BEA4(0);
                else
                    sub_0802BE50();
            } else {
                sub_0802C71C();
                gUnk_03000B90.fn();
            }
            gUnk_0300196C = gUnk_030019DC = 1;
            sub_080035C0(1, 1);
        }
    } else if (gUnk_03000150 == 0) {
        *(volatile u16 *)0x04000000 &= 0x7FFF;
        gUnk_03001B98 = 1;
        if (gUnk_030009C0 == 0xE)
            sub_080070E8(0xF, 0);
        else
            sub_080070E8(6, 0);
    } else if (gUnk_03000150 == 3) {
        if (gUnk_030009C0 == 0xE) {
            gUnk_03000B90.fn();
            if (gUnk_03000B90.x12 == 2)
                sub_0802BEA4(0);
            else
                sub_0802BE50();
        }
    }
}
