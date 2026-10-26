/* NONMATCHING: body identical; registers only (prev lands in r7 and end in r8, the ROM has end in r7 and prev in ip) */
#include "global.h"

struct Obj {
    u32 x00;
    u32 x04;
};

struct Slot {
    s32 x00;
    u32 x04;
    struct Obj *x08;
};

struct Unk0170 {
    u8 pad[0x1C];
    struct Slot *x1C;
};

struct Tbl {
    u8 pad[8];
    u32 ents[0x1001];
    u16 a[0x1000];
    u16 b[0x1000];
};
extern struct Tbl *gUnk_0807820C;
extern struct Unk0170 gUnk_03000170;

void sub_0802D1DC(struct Slot *s, u32 i);

void sub_0802D140(s32 *box, u32 arg)
{
    s32 prev = -1;
    u32 end = (box[2] >> 11) + (arg & -0x40);

    for (; arg <= end;) {
        
        u32 t = gUnk_0807820C->a[arg];
        u32 u = gUnk_0807820C->b[arg];
        u32 next = arg + 1;

        if (t == 6 && u != prev) {
            u8 *ent = (u8 *)&gUnk_0807820C->ents[u];
            struct Slot *s = gUnk_03000170.x1C;
            struct Slot *e = s + 12;

            for (; s < e; s++) {
                if (s->x00 == -1) {
                    s->x08->x00 = (*(u32 *)ent << 9) >> 25;
                    s->x08->x04 = ent[3];
                    sub_0802D1DC(s, 1);
                    break;
                }
            }
        }
        prev = u;
        arg = next;
    }
}
