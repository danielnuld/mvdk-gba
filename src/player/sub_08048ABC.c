#include "player.h"

struct ActionList {
    u8 pad_00[0x8];
    u32 x08;
};

extern u8 gUnk_03001990;

s32 sub_0804F214(void);
void sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_0807204C(s32, s32, s32);
void sub_0804F1E8(s32);
void sub_0803ACFC(struct Player *);

u8 sub_08048ABC(struct Player *p, void *a)
{
    if ((gUnk_03001990 & 0x20) && p->x0B != -1) {
        struct Player *o = &gPlayer[p->x0B];
        if (o->x00 == 8 && (((struct ActionList *)o->x84)->x08 & 0x1000) && sub_0804F214()) {
            sub_08071990(0x89, 8, 0x10, 0x40, 0, 0x80, 0);
            sub_0807204C(2, 0x80, 0);
            sub_0804F1E8(0);
            o->x5C |= 0x100;
            sub_0803ACFC(o);
            return 1;
        }
    }
    return 0;
}
