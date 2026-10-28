/* NONMATCHING: 104 -> 82 (round 10) -> 30 (round 11: two-level do { } while (0) around both `r = sub_0800FA04(5, 0, 0)`
   and `gUnk_03000BD8 = gUnk_03000080 = r` raises r (reg 25, 364 insns) above &gUnk_03000081, fixing the global r5/r6 swap;
   a do-while hill-climb over the c>1 statements found nothing more; k typed u8/s16/u32/int same, literal 0xF worse). The c>1 branch now has the ROM's two zero pseudos (r5 for the 0x80/BD8 stores,
   a second one for the call args): cse's skip-blocks path carried r == z == 0 across the `if (gUnk_03000081 == 8)` join;
   a redundant `r = 0;` inside that if-body invalidates r on the skip path (and is deleted as a no-op), so the stores
   written `= r` keep r. The (5,0,0) branch's args use a block-scoped z5 (ROM r2). Left: hard regs rotated
   (&gUnk_03000081 r5 vs ROM r6, r r6 vs r5), z gets r7 where the ROM has ip (the 0x3D42 HImode constant pseudo should
   take r7: do-while(0) on `*b = 0x3D42` up to 6 levels did not fix it together), k merges with the stored 0xF in the
   c>1 branch (ROM: movs r0,#0xf; movs r4,#0xf) and the second `*p = 0xF` reloads the constant. Earlier rounds: stores
   `= r` alone, z = 0 moved, dead z--/r--, z/r typed u8/u16/s32, do-while(0) on z = 0 (all 104).
   Round 12: the c>1 and r2 arms share `*p = 0xF; ... *p = 0xF;` (the 0x3D42/BLDALPHA block): as a static inline
   `volatile u16 *fade(u16 *p, s32 k)` called with k = 0xF, k becomes its own pseudo (ROM movs r0,#0xf; movs r4,#0xf),
   but z then merges with r again (args from r5) and b/the stored 0xF swap r2/r4 (80 lines; u16/u32/u8/s16 k, the
   store constant as a parameter, the first store outside: same). Greedy asm/do-while insertions on the old form: 30. */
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
    volatile u16 *b;
    s32 k;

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
            z = 0;
            k = 0xF;
            do { *p = 0xF; } while (0);
            b = (volatile u16 *)0x04000050;
            *b = 0x3D42;
            b++;
            *b = ((k - *p) << 8) | *p;
            v = 6;
            p[3] = 5;
            gUnk_03000083 = v;
            *(volatile u16 *)0x04000000 = 0x1F40;
            *p = 0xF;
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
                p = gUnk_03000094;
                { u32 z5 = 0;
                *p = 0xF;
                REG_BLDALPHA = 0xF;
                gUnk_03000081 = 8;
                sub_08071990(0xB1, 8, 0x10, 0x40, z5, 0x80, z5); }
            } else {
                r2 = sub_0800FA04(1, 5, 0);
                if (r2) {
                    gUnk_03000BD4 = gUnk_03000081 = 6;
                    gUnk_03000BD8 = gUnk_03000080 = 0;
                    p = gUnk_03000094;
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
