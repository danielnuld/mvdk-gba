/* NONMATCHING: registers only; the prologue extension order differs (ROM: lsrs r7, lsls r0, asrs r5; ours: asrs r5, lsls r0, lsrs r7) */
#include "global.h"

struct SprSet;
struct XY {
    s32 x;
    s32 y;
};

extern struct SprSet gUnk_080A8290;
extern struct SprSet gUnk_080A82A8;
extern struct SprSet gUnk_080A82C0;
extern struct SprSet gUnk_080A8248;
extern struct SprSet gUnk_080A8260;
extern struct SprSet gUnk_080A8278;
extern struct XY gUnk_080A7DF8[];
extern u16 gUnk_030002DA;
extern u16 gUnk_030002DC;
extern u16 gUnk_030002DE;
extern u16 gUnk_030002D4;
extern u16 gUnk_030002D6;
extern u16 gUnk_030002D8;
extern u8 gUnk_030002E9;
extern u8 gUnk_030002EA;

void sub_080361CC(struct SprSet *, u16, u8, u8, s16, s16);
void sub_080362C4(struct SprSet *, u16, u8, u8, s16, s16);

void sub_080363D8(u32 a, u8 b, u8 c)
{
    s32 i = (s8)b;


    if (b == (u8)a && (c & 0x40)) {

        sub_080361CC(&gUnk_080A8290, gUnk_030002DA, gUnk_030002E9, 1, gUnk_080A7DF8[i].x + 1, gUnk_080A7DF8[i].y + 0x11);
        sub_080361CC(&gUnk_080A82A8, gUnk_030002DC, gUnk_030002EA, 1, gUnk_080A7DF8[i].x + 10, gUnk_080A7DF8[i].y + 0x11);
        sub_080361CC(&gUnk_080A82C0, gUnk_030002DE, gUnk_030002E9, 1, gUnk_080A7DF8[i].x + 0x13, gUnk_080A7DF8[i].y + 0x11);
    } else {
        if (c & 1)
            sub_080362C4(&gUnk_080A8248, gUnk_030002D4, 0, 0, gUnk_080A7DF8[(s8)b].x + 1, gUnk_080A7DF8[(s8)b].y + 0x11);
        if (c & 2)
            sub_080362C4(&gUnk_080A8260, gUnk_030002D6, 0, 0, gUnk_080A7DF8[(s8)b].x + 10, gUnk_080A7DF8[(s8)b].y + 0x11);
        if (c & 4)
            sub_080362C4(&gUnk_080A8278, gUnk_030002D8, 0, 0, gUnk_080A7DF8[(s8)b].x + 0x13, gUnk_080A7DF8[(s8)b].y + 0x11);
    }
}
