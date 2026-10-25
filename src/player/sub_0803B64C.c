#include "player.h"

struct Unk03001998 {
    u8 pad[0x14];
    s32 x14;
    u8 pad18[0x8];
    s32 x20;
};

struct PlayerAnimB {
    u8 pad[0xC];
    u32 xC;
};

struct PlayerCmd {
    u16 x00;
    u16 x02;
    u8 pad04[0x18];
    u32 x1C;
    u8 pad20[0x8];
};

extern struct Unk03001998 *gUnk_03001998;
extern u32 gUnk_03001A1C;
extern u32 gUnk_030019A0;

void *memset(void *, int, u32);
void sub_0803ED98(struct Player *, struct PlayerCmd *, u16);
void sub_08071E14(u32);

int sub_0803B64C(struct Player *p)
{
    struct PlayerCmd a;
    struct PlayerCmd b;
    s32 d;
    s32 ad;
    s32 ox, px;

    if ((p->y >> 8) == (gUnk_03001998->x14 >> 8) && (s8)p->x0B == -1 && (s8)p->x43 == -1
        && (((struct PlayerAnimB *)p->x84)->xC & 0x4000)) {
        px = p->x >> 8;
        ox = (gUnk_03001998->x20 >> 8) + 16;
        d = px - ox;
        ad = d;
        if (d < 0)
            ad = -d;
        if ((u32)(ad - 3) <= 20) {
            gUnk_03001A1C |= 0x100;
            gUnk_030019A0 |= 0x800;
            if (d > 0) {
                struct PlayerCmd *s = &a;
                memset(s, 0, sizeof(*s));
                s->x02 = 0x238;
                s->x1C = 0x100800;
                sub_0803ED98(p, &a, 0x238);
                sub_08071E14(0x12);
                p->x46 = 0;
                return 1;
            } else {
                struct PlayerCmd *s = &b;
                memset(s, 0, sizeof(*s));
                s->x02 = 0x239;
                s->x1C = 0x100800;
                sub_0803ED98(p, s, 0x239);
                sub_08071E14(0x12);
                p->x46 = 0;
                return 1;
            }
        }
    }
    return 0;
}
