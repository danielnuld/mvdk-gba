/* NONMATCHING: 2 insns: `f = d & 4` comes out as `ands r6, r0` (f tied to the dying d) where the ROM has
 * `movs r0,#4; ands r0, r6`. The -1 as a `register asm("r5")` local fixed the d/-1 swap (was 28 lines); a separate
 * `r = sub_0804A244() & 1` fixed the table-load order. With d itself as an r6 register var the ands matches but
 * the t temp then coalesces into r6 (ROM: t in r1, `adds r6, r1, #0` after the join). */
#include "player.h"

extern s16 gUnk_03001724;
extern u32 gUnk_0300030C;
extern u32 gUnk_03000B54;
extern s32 gUnk_03000310;
extern u32 gUnk_080B51C0[][2];

s32 sub_0804A244(void);
void sub_08071D9C(u32);
s32 sub_08071990(u32, u32, u32, u32, u32, u32, u32);

void sub_080382EC(struct Player *a, s32 b, u32 flags, s32 d)
{
    if (d != 0xFF) {
        u32 v = a->x9C;
        register s32 m asm("r5") = -1;
        if (v != m)
            sub_08071D9C(v);
        a->x9C = m;
        a->x46 = 0;
    }
    if (b > 0 && d != 0xFF) {
        s32 vol;
        s32 pan;
        u8 f;
        {
            s32 t = (flags & 0x100) ? 0x14 : 8;
            d = t;
        }
        pan = (a->x >> 8) - gUnk_03001724;
        if (pan < 0)
            pan = 0;
        if (pan > 0xF0)
            pan = 0xF0;
        vol = (pan + 8) >> 1;
        if (b - 1 == 6) {
            if (gUnk_0300030C - gUnk_03000B54 - 1 > 0x31) {
                gUnk_03000310 = 0;
            } else {
                gUnk_03000310++;
                if (gUnk_03000310 > 2)
                    gUnk_03000310 = 1;
                { u32 r = sub_0804A244() & 1; b = gUnk_080B51C0[gUnk_03000310][r] + 1; }
            }
            gUnk_0300030C = gUnk_03000B54;
        }
        a->x9C = sub_08071990(b - 1, d, 0x10, (u8)vol, 0, 0x80, 0);
        f = d & 4;
        if (f == 0) {
            a->x9C = -1;
            a->x46 = f;
        } else {
            a->x46 = b;
        }
    }
}
