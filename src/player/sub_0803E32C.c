#include "player.h"

struct Unk0803E32C {
    u8 x00;
    u8 pad_01[0x9];
    u8 x0A;
    u8 pad_0B[0x5];
    s16 x10;
    u8 pad_12[0xA];
    u32 x1C;
};

extern u32 gUnk_03001A1C;

void sub_0803E128(s16, u8);

void sub_0803E32C(struct Player *p, struct Unk0803E32C *d)
{
    if (gUnk_03001A1C & 0x40) {
        sub_0803E128(p->x48, d->x0A);
        if (d->x1C & 0x800) {
            if ((u16)(p->x04 - 0x132) <= 1) {
                struct Player *o = &gPlayer[p->x48];
                o->x += -0x1000;
                o->y += -0x2000;
            }
            p->x5C &= 0xFDFFFFFF;
            p->x48 = -1;
        }
    } else if (p->x00 == 0) {
        if (gUnk_03001A1C & 1) {
            if (d->x1C & 0x400)
                p->x48 = p->x4C;
        } else if (d->x00 != 0x38) {
            struct Player *o = gPlayer;
            s16 j;
            s32 v;
            s16 id;

            j = 0;
            id = d->x10;
            for (; j < 20; j++, o++) {
                if (o->x98 != 0 && o->x00 == id) {
                    v = o->x3D;
                    goto found;
                }
            }
            v = -1;
        found:
            p->x48 = (s8)v;
        }
        if ((s32)p->x48 > 0)
            sub_0803E128(p->x48, d->x0A);
    } else if (p->x00 == 0x6C || p->x00 == 0xC4) {
        if ((s32)p->x48 > 0)
            sub_0803E128(p->x48, d->x0A);
    } else {
        if ((s32)p->x48 > 0)
            sub_0803E128(p->x48, d->x0A);
    }
}
