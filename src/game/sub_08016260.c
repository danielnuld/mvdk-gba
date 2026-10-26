#include "global.h"
#include "gba.h"

extern s8 gUnk_03000081;
extern u8 gUnk_03000080;
extern u8 gUnk_03000082;
extern u8 gUnk_03000083;
extern u8 gUnk_03000B80;
extern u8 gUnk_03000BD4;
extern u8 gUnk_03000BD8;
extern u16 *gUnk_03000094;

s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
u8 sub_080103C8(u8 a, u8 b);
u8 sub_08014BD0(void);
void sub_080150F0(u32 a);

void sub_08016260(void)
{
    u32 r;
    u8 v;
    u16 *p;
    u32 z;
    u32 z2;

    if (gUnk_03000081 <= 4) {
        r = sub_080103C8(gUnk_03000B80, gUnk_03000081);
        if (r) {
            gUnk_03000081++;
            gUnk_03000BD4 = gUnk_03000081;
            gUnk_03000BD8 = gUnk_03000080 = 0;
            v = 3;
            p = gUnk_03000094;
            z = 0;
            p[3] = 5;
            gUnk_03000083 = v;
            *(volatile u16 *)0x04000000 = 0x1F40;
            *p = 0xF;
            REG_BLDALPHA = 0xF;
            sub_08071990(0xB1, 8, 0x10, 0x40, z, 0x80, z);
        } else {
            sub_08071990(0x1B, 8, 0x10, 0x40, r, 0x80, r);
        }
    } else if (gUnk_03000081 == 5) {
        r = sub_080103C8(gUnk_03000B80, 5);
        if (r) {
            gUnk_03000081++;
            gUnk_03000BD4 = gUnk_03000081;
            gUnk_03000BD8 = gUnk_03000080 = 0;
            v = 0xD;
            gUnk_03000083 = v;
            *(volatile u16 *)0x04000000 = 0x1F40;
            *gUnk_03000094 = (z2 = 0, 0xF);
            REG_BLDALPHA = 0xF;
            sub_08071990(0xB1, 8, 0x10, 0x40, z2, 0x80, z2);
        } else {
            sub_08071990(0x1B, 8, 0x10, 0x40, r, 0x80, r);
        }
    } else {
        r = sub_08014BD0();
        if (r) {
            gUnk_03000082 = 3;
            gUnk_03000BD4 = gUnk_03000081 = 1;
            gUnk_03000BD8 = gUnk_03000080 = 0;
            v = 7;
            gUnk_03000083 = v;
            *(volatile u16 *)0x04000000 = 0x1F40;
            sub_080150F0(4);
            sub_08071990(0xB7, 8, 0x10, 0x40, 0, 0x80, 0);
        } else {
            sub_08071990(0x1B, 8, 0x10, 0x40, r, 0x80, r);
        }
    }
}
