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
extern u8 gUnk_030019F0;
extern struct Player *gUnk_030019AC;
extern u8 gUnk_03001990;

void sub_0803E128(s16, u8);
void sub_0803ACFC(struct Player *);
u8 sub_0803F9A8(struct Player *, u32, u32);

void sub_0803E444(struct Player *p, struct Unk0803E32C *d, s32 k)
{
    struct Player *o;

    p->x5C &= 0xFDFFFFFF;
    if ((s32)p->x48 < 0)
        return;
    if (p->x00 == 0) {
        if (gUnk_03001A1C & 1)
            gUnk_03001A1C |= 4;
        if (gUnk_03001A1C & 0x10)
            gUnk_03001A1C &= ~0x10;
    }
    if (d->x1C & 0x1000)
        sub_0803E128(p->x48, d->x0A);
    o = &gPlayer[p->x48];
    if (o->x00 == 8)
        return;
    if (o->x5C & 0x40000) {
        o->x30 = 0;
        o->x = p->x;
        o->y = p->y - 0x400;
        o->x32 = 0xFF00;
    } else if (p->x00 == 0) {
        if (gUnk_030019F0 == o->x3D) {
            gUnk_030019F0 = 0xFF;
            gUnk_030019AC->x36 = 0;
        }
        if ((d->x1C & 0x100000) || p->x30 < 0) {
            o->x += 0x220;
            if (k == 0x165) {
                if (gUnk_03001990 & 0x20)
                    o->x60 |= 0x10000;
            } else if (p->x32 != 0) {
                if (p->x30 == 0)
                    o->x60 |= 0x20000;
                else
                    o->x60 |= 0x80000;
            }
            o->x5C |= 0x400;
            sub_0803ACFC(o);
            o->x += 0x100;
            o->x30 = 0xFE60;
            o->x32 = 0x100;
        } else if ((d->x1C & 0x200000) || p->x30 > 0) {
            o->x += -0x220;
            if (k == 0x166) {
                if (gUnk_03001990 & 0x20)
                    o->x60 |= 0x10000;
            } else if (p->x32 != 0) {
                if (p->x30 == 0)
                    o->x60 |= 0x20000;
                else
                    o->x60 |= 0x80000;
            }
            o->x5C |= 0x800;
            sub_0803ACFC(o);
            o->x += -0x100;
            o->x30 = 0x1A0;
            o->x32 = 0x100;
        } else {
            if (sub_0803F9A8(p, 0x200, 0))
                o->x += 0x200;
            else
                o->x += -0x200;
            if (gUnk_03001990 & 0x20)
                o->x60 |= 0x10000;
            o->x60 |= 0x40000;
            sub_0803ACFC(o);
            o->y += -0x100;
            o->x30 = 0;
            o->x32 = 0x150;
        }
    }
    p->x48 = -1;
    gUnk_03001A1C &= ~0x60;
}
