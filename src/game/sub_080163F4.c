#include "global.h"
#include "gba.h"

extern s8 gUnk_03000081;
extern u8 gUnk_03000080;
extern u8 gUnk_03000082;
extern u8 gUnk_03000083;
extern u8 gUnk_03000BD4;
extern u8 gUnk_03000BD8;
extern u16 *gUnk_03000094;

s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
u8 sub_0800FA04(u32 a, u32 b, u32 c);
void sub_080150F0(u32 a);

void sub_080163F4(void)
{
    s32 c = gUnk_03000081;
    u8 v;
    u32 r;
    u32 r2;
    u32 z;
    u16 *p;
    u32 f;

    if (c > 0) {
        if (c == 1) {
            gUnk_03000082 = c;
            gUnk_03000BD4 = gUnk_03000081 = 6;
            gUnk_03000BD8 = gUnk_03000080 = 0;
            v = 9;
            gUnk_03000083 = v;
            *(volatile u16 *)0x04000000 = 0x1F40;
            sub_080150F0(5);
            sub_08071990(0xB7, 8, 0x10, 0x40, 0, 0x80, 0);
        } else if (c > 1) {
            p = gUnk_03000094;
            r = 0;
            asm("" :: "r"(r));
            z = 0;
            { s32 k = 0xF; volatile u16 *b;
            { f = 0xF; asm("" : "+r"(k), "+r"(f));
            do { *p = f; } while (0);
            b = (volatile u16 *)0x04000050;
            *b = 0x3D42;
            b++;
            *b = ((k - *p) << 8) | *p;
            v = 6;
            p[3] = 5;
            gUnk_03000083 = v;
            *(volatile u16 *)0x04000000 = 0x1F40;
            *p = f; } }
            if (gUnk_03000081 == 8)
                { gUnk_03000081--; r = 0; }
            gUnk_03000081--;
            gUnk_03000BD4 = gUnk_03000081;
            do { do { gUnk_03000BD8 = gUnk_03000080 = r; } while (0); } while (0);
            sub_08071990(0xB1, 8, 0x10, 0x40, z, 0x80, z);
        } else {
            do { do { r = sub_0800FA04(5, 0, 0); } while (0); } while (0);
            if (r) {
                gUnk_03000BD4 = gUnk_03000081 = 7;
                gUnk_03000BD8 = gUnk_03000080 = 0;
                v = 0x10;
                gUnk_03000083 = v;
                *(volatile u16 *)0x04000000 = 0x1F40;
                { u16 *q = gUnk_03000094; u32 z5 = 0;
                *q = 0xF;
                REG_BLDALPHA = 0xF;
                gUnk_03000081 = 8;
                sub_08071990(0xB1, 8, 0x10, 0x40, z5, 0x80, z5); }
            } else {
                r2 = sub_0800FA04(1, 5, 0);
                if (r2) {
                    gUnk_03000BD4 = gUnk_03000081 = 6;
                    gUnk_03000BD8 = gUnk_03000080 = 0;
                    p = gUnk_03000094;
                    { s32 k = 0xF; volatile u16 *b;
                    { f = 0xF; asm("" : "+r"(k), "+r"(f));
                    *p = f;
                    b = (volatile u16 *)0x04000050;
                    *b = 0x3D42;
                    b++;
                    *b = ((k - *p) << 8) | *p;
                    v = 6;
                    p[3] = 5;
                    gUnk_03000083 = v;
                    *(volatile u16 *)0x04000000 = 0x1F40;
                    *p = f;
                    *b = f; } }
                    gUnk_03000081 = 7;
                    sub_08071990(0xB1, 8, 0x10, 0x40, 0, 0x80, 0);
                } else {
                    sub_08071990(0x1B, 8, 0x10, 0x40, r2, 0x80, r2);
                }
            }
        }
    } else {
        gUnk_03000082 = 1;
        gUnk_03000BD4 = gUnk_03000081 = 7;
        gUnk_03000BD8 = gUnk_03000080 = 0;
        v = 9;
        gUnk_03000083 = v;
        *(volatile u16 *)0x04000000 = 0x1F40;
        sub_080150F0(5);
        sub_08071990(0xB7, 8, 0x10, 0x40, 0, 0x80, 0);
    }
}
