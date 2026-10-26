#include "global.h"

struct Item {
    u8 pad[0xC];
    u8 x0C;
};

struct Obj {
    u8 pad[8];
    struct Item *x08;
};

struct Slot {
    s32 x00;
    u8 x04;
    u8 pad[3];
    struct Obj *x08;
};

struct Pair {
    struct Item *a;
    struct Item *b;
};

struct Unk0170 {
    struct Pair pair[3];
    s32 x18;
    struct Slot *x1C;
    s32 x20;
};

extern u32 gUnk_03001A1C;
extern u8 gUnk_03001A38;
extern struct Unk0170 gUnk_03000170;

u32 sub_080721A8(s32);
s32 sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_08071D9C(s32);
void sub_0802D1DC(struct Slot *s, u32 i);

void sub_0802CF78(void)
{
    s32 n = 0;
    struct Slot *s;
    struct Slot *e;

    if ((gUnk_03001A1C & 8) == 0 && gUnk_03000170.x1C != 0 && gUnk_03001A38 != 1) {
        s = gUnk_03000170.x1C;
        e = s + 12;
        for (; s < e; s++) {
            if (s->x00 == -1)
                continue;
            if (s->x00 > 2)
                continue;
            if (s->x00 == 2) {
                s->x00 = -1;
                continue;
            }
            n++;
            if (gUnk_03000170.x20 == -1 || sub_080721A8(gUnk_03000170.x20) != 0)
                gUnk_03000170.x20 = sub_08071990(0x6D, 4, 0x10, 0x40, 0, 0x80, 0);
            if (s->x04 != 0) {
                s->x04--;
            } else {
                struct Obj *o = s->x08;
                struct Item *v;

                o->x08 = (struct Item *)((u32)o->x08 + gUnk_03000170.x18);
                v = o->x08;
                if (v == gUnk_03000170.pair[s->x00].b) {
                    sub_0802D1DC(s, 2);
                } else {
                    s->x04 = v->x0C;
                }
            }
        }
        if (n == 0 && gUnk_03000170.x20 != -1) {
            sub_08071D9C(gUnk_03000170.x20);
            gUnk_03000170.x20 = -1;
        }
    }
}
