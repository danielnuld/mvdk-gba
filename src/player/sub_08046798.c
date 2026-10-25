#include "player.h"

struct ActionList {
    u8 pad_00[0x8];
    u32 x08;
};

extern u8 gUnk_03001990;

s8 sub_08043B48(struct Player *p);
void sub_0800EFD8(s32 x, s32 y, s32 type);
void sub_0803ACFC(struct Player *p);

u8 sub_08046798(struct Player *p)
{
    struct Player *o;

    if (gUnk_03001990 & 0x20) {
        if (p->x0B != -1) {
            o = &gPlayer[p->x0B];
            if (o->x00 == 8)
                return 0;
            if (!(((struct ActionList *)o->x84)->x08 & 0x1000))
                return 0;
            if (o->x00 == 0x12)
                sub_0800EFD8((s32)o->x10 >> 8, (s32)o->x14 >> 8, 0x12);
            o->x5C |= 0x100;
            sub_0803ACFC(o);
            return 1;
        } else {
            s8 slot = sub_08043B48(p);
            if (slot > 0) {
                o = &gPlayer[slot];
                if (o->x00 == 0x12)
                    sub_0800EFD8((s32)o->x10 >> 8, (s32)o->x14 >> 8, 0x12);
                o->x5C |= 0x100;
                sub_0803ACFC(o);
                p->x0B = slot;
                return 1;
            }
        }
    }
    return 0;
}
