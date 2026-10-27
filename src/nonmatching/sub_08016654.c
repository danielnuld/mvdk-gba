/* NONMATCHING: matches only with register asm("rN") pins (kept below). Pin-free (s32 k) differs only in the order of the two movs #0xf: CSE rewrites the HI store constant as (subreg:HI k), so the first-set pseudo carries the 3 stores and the second the subtraction (ROM: the reverse). Tried k types, placements, chained k/=*p, k -= *p, inline helpers. */
#include "global.h"
#include "gba.h"

struct Tbl {
    u32 x0;
};

extern s8 gUnk_03000081;
extern u8 gUnk_03000080;
extern u8 gUnk_03000083;
extern u8 gUnk_03000B80;
extern u8 gUnk_03000BD4;
extern u8 gUnk_03000BD8;
extern u16 *gUnk_03000094;
extern struct Tbl gUnk_08B2CDF4;

s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
u8 sub_080103C8(u8 a, u8 b);
u8 sub_0800FA04(u32 a, u32 b, u32 c);

void sub_08016654(void)
{
    s8 c;
    u32 u;
    u32 r;
    u8 v;

    if (gUnk_03000081 <= gUnk_08B2CDF4.x0) {
        u = (u8)gUnk_03000081;
        c = gUnk_03000081;
        if (c == 0) {
            gUnk_03000081 = u + 1;
            gUnk_03000BD4 = gUnk_03000081;
            gUnk_03000BD8 = gUnk_03000080 = 0;
            sub_08071990(0xB1, 8, 0x10, 0x40, c, 0x80, c);
        } else if (c <= 5) {
            r = sub_080103C8(gUnk_03000B80, u - 1);
            if (r) {
                register s32 k asm("r0");
                u16 *p;
                u32 z;
                volatile u16 *b;

                gUnk_03000081++;
                gUnk_03000BD4 = gUnk_03000081;
                gUnk_03000BD8 = gUnk_03000080 = 0;
                p = gUnk_03000094;
                z = 0;
                k = 0xF;
                *p = 0xF;
                b = (volatile u16 *)0x04000050;
                *b = 0x3D42;
                b++;
                *b = ((k - *p) << 8) | *p;
                v = 6;
                p[3] = 5;
                gUnk_03000083 = v;
                *(volatile u16 *)0x04000000 = 0x1F40;
                *p = 0xF;
                *b = 0xF;
                sub_08071990(0xB1, 8, 0x10, 0x40, z, 0x80, z);
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, r, 0x80, r);
            }
        } else {
            r = sub_0800FA04(5, 0, 0);
            if (r) {
                if (gUnk_03000081 == 6) {
                    u16 *p;
                    u32 z;

                    gUnk_03000081++;
                    gUnk_03000BD4 = gUnk_03000081;
                    gUnk_03000BD8 = gUnk_03000080 = 0;
                    v = 0x10;
                    gUnk_03000083 = v;
                    *(volatile u16 *)0x04000000 = 0x1F40;
                    p = gUnk_03000094;
                    z = 0;
                    *p = 0xF;
                    REG_BLDALPHA = 0xF;
                    sub_08071990(0xB1, 8, 0x10, 0x40, z, 0x80, z);
                } else if (gUnk_03000081 == 7) {
                    register s32 k asm("r0");
                    u16 *p;
                    u32 z;
                    volatile u16 *b;

                    gUnk_03000BD4 = gUnk_03000081 = 0;
                    gUnk_03000BD8 = gUnk_03000080 = 0;
                    p = gUnk_03000094;
                    z = 0;
                    k = 0xF;
                    *p = 0xF;
                    b = (volatile u16 *)0x04000050;
                    *b = 0x3D42;
                    b++;
                    *b = ((k - *p) << 8) | *p;
                    v = 6;
                    p[3] = 5;
                    gUnk_03000083 = v;
                    *(volatile u16 *)0x04000000 = 0x1F40;
                    *p = 0xF;
                    *b = 0xF;
                    sub_08071990(0xB1, 8, 0x10, 0x40, z, 0x80, z);
                } else {
                    sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
                }
            } else {
                sub_08071990(0x1B, 8, 0x10, 0x40, r, 0x80, r);
            }
        }
    } else {
        sub_08071990(0x1B, 8, 0x10, 0x40, 0, 0x80, 0);
    }
}
