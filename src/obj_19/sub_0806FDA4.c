#include "global.h"

extern u16 gKeysPressed;
extern u8 gUnk_03001B98;
extern u8 gUnk_03000A10[];
extern u16 gUnk_03000740;
extern u16 gUnk_03001724;
extern u16 gUnk_0300074E;
extern u16 gUnk_030012F4;
extern u16 gUnk_03000750;
extern u16 gUnk_030012A0;
extern u16 gUnk_03001710;
extern u8 gUnk_03001B90;
extern s32 gUnk_030009C0;
extern u32 gUnk_03000754;
extern u8 gUnk_03000C28;

s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_08029E7C(void);
void sub_08071C24(void);
void sub_0806F9D0(void);
void sub_0806FCC4(void);
void sub_0806FB90(void);

void sub_0806FDA4(void)
{
    if ((gKeysPressed & 0xA) || gUnk_03001B98) {
        gUnk_03000A10[0x30] = 1;
        *(volatile u16 *)0x04000000 = gUnk_03000740;
        gUnk_03001B98 = 0;
        sub_08029E7C();
        gUnk_03001724 = gUnk_0300074E;
        gUnk_030012F4 = gUnk_03000750;
        gUnk_030012A0 = gUnk_0300074E << 1;
        gUnk_03001710 = gUnk_03000750 << 1;
        if (gUnk_03001B90 != 5) {
            u32 *dst;
            gUnk_03001B90 = 5;
            sub_08071C24();
            if (gUnk_030009C0 == 0xD) {
                dst = &gUnk_03000754;
                *dst = sub_08071990(0x12, 0xC, 0x10, 0x40, 0, 0x80, 0);
            }
        }
    } else {
        switch (gUnk_03001B90) {
        case 2:
            sub_0806F9D0();
            break;
        case 3:
            if (gUnk_03000C28 == 0) {
                gUnk_03001B90 = 4;
                *(volatile u16 *)0x04000000 = gUnk_03000740;
            }
            break;
        case 4:
            sub_0806FCC4();
            break;
        case 5:
            sub_0806FB90();
            break;
        }
    }
}
