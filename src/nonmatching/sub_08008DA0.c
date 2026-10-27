/* NONMATCHING: struct-typed gUnk_03000A10 gives the ROM reload of *e and "t * u * 2" its unfolded second polynomial; left: the ROM
   loads &gUnk_03000A10 into r8 and adds 0x9C/0x82 per iteration (ours: sym+0x9C literal), o spilled to the stack, (u*2)*t operand order in the first.
   Round 9: `i = 0; if (i < n) { b = &gUnk_03000A10; do { s32 *p; s32 *e; u32 o = i << 2; p = b->x9C; e = (s32 *)(o + (u32)p); ...
   } while (++i < n); }` gives the ROM base register (loaded after the entry test, +0x9C in the loop, lsls/base/adds order:
   b and p as pointer locals stop the symbol+0x9C fold) but 128 lines: the x82 address comes after u (ROM: before, spilled)
   and registers shift; a q = &b->x82[i] pointer first: 154+; polynomial operand rewrites, do-while(0) on B6C/1A1C/k: no gain */
#include "global.h"

struct Cnt {
    u8 pad[0x34];
    s8 x34;
};

struct Bar {
    u8 pad[0x82];
    u16 x82[6];
    u16 x8E[7];
    s32 x9C[6];
};

extern struct Cnt *gUnk_030019AC;
extern struct Bar gUnk_03000A10;
extern s32 gUnk_03000B6C;
extern u32 gUnk_03001A1C;
extern u16 gUnk_03000A9E[];

void sub_08008DA0(void)
{
    u8 i;
    s32 k;
    s32 t, u;

    k = 0x60;
    for (i = 0; i < gUnk_030019AC->x34; i++) {
        s32 *e = &gUnk_03000A10.x9C[i];
        if (*e <= 0x100) {
            t = *e;
            u = 0x100 - t;
            gUnk_03000A10.x82[i] = (u * u * k + u * 2 * t * 0x97 + t * t * 0x97) >> 16;
            t = *e;
            u = 0x100 - t;
            gUnk_03000A9E[i] = ((u * u + t * u * 2) * 16 + t * t) >> 16;
            *e += 3;
            if (*e > 0x100) {
                if (i == 5)
                    gUnk_03000B6C += 0x1388;
                else
                    gUnk_03000B6C += 1000;
                if (i == gUnk_030019AC->x34 - 1)
                    gUnk_03001A1C |= 0x4300;
            }
        }
        k -= 13;
    }
}
