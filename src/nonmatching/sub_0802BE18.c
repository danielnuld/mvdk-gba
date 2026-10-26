/* NONMATCHING: ROM keeps 0x68 in r3 (movs r3,#0x68) for the compare; agbcc folds it to an immediate */
#include "global.h"
struct H { u32 flags; u8 pad[0x64]; u32 x68; };
u32 sub_0802BE18(struct H *p)
{
    u32 n = sizeof(struct H);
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
