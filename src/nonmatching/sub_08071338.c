/* NONMATCHING: params x/y get sb/sl in ours, ROM spills them to the stack (pseudos left unallocated by global
 * though sb/sl are free: reload's r3 loads them from sp+4/sp+8 after the zero at sp). Not volatile (that gives
 * the slots before zero and loads into r1). Tried param types, local copies in every order (the sibling
 * sub_08070344 matched that way), shift at top/end, zero as u32, an inline taking &x/&y, s32 flag with u8/s32 copies in every order (the sub_0805B828 fix), x/y in an s32[2] (worse). */
#include "../sound/snd.h"

struct SndEnt *sub_08034854(u32);
void CpuSet(void *, void *, u32);

#define E ((struct SndEnt *)((u8 *)gUnk_03001E50.tbl + gUnk_0300199C * 0x18 - 0x18))

void sub_08071338(s32 x, s32 y, u8 flag)
{
    u16 zero;

    if (gUnk_03001E50.tbl == 0) {
        gUnk_03001E50.tbl = sub_08034854(0xC0);
        zero = 0;
        CpuSet(&zero, gUnk_03001E50.tbl, 0x01000060);
        gUnk_03001E50.x88 = 0;
    }
    E->x08 = 1;
    if (flag)
        E->x0E = 1;
    else
        E->x0E = flag;
    E->x0A = x << 3;
    E->x0C = y << 3;
    E->x10 = 1;
}
