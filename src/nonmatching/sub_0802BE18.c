/* NONMATCHING: ROM keeps 0x68 in r3 (movs r3,#0x68 at entry, cmp r1,r3). Note the bound is 0x68, not sizeof(struct H) = 0x6C: with n = 0x68 only that movs/cmp differ (5 lines). Tried: n as u32/s32/u16/u8, register, const, static const, offsetof, n used in the address too, an inline with n as a parameter (u16/u32/s32): agbcc always folds it to cmp #0x68 */
#include "global.h"
struct H { u32 flags; u8 pad[0x64]; u32 x68; };
u32 sub_0802BE18(struct H *p)
{
    u32 n = 0x68;
    if (p == 0) return 0;
    if ((s32)p->flags < 0) {
        if ((p->flags & 0x7FFFFFFF) > n) {
            if (p->x68) {
                if (*(u16 *)((u8 *)p + p->x68 + 2)) return 1;
            }
        }
    }
    return 0;
}
