#include "player.h"

struct AnimReq {
    u8 x00;
    u8 x01;
    u16 x02;
    u8 pad_04[0x18];
    u32 x1C;
    u8 pad_20[0x8];
};

extern u16 gUnk_03000428;
extern struct Player *gUnk_030019AC;
extern u32 gUnk_03001A1C;

void *memset(void *, int, u32);
void sub_0803ED98(struct Player *, struct AnimReq *, u32);
void sub_080410B4(u8 a, u32 b, u32 c);

void sub_0805A760(s16 a)
{
    struct AnimReq r1;
    struct AnimReq r2;
    struct AnimReq *r;

    gUnk_03000428 = 0xB4;
    if (a == 0) {
        r = &r1;
        memset(r, 0, sizeof(*r));
        r->x00 = 0x25;
        r->x02 = 3;
        r->x1C = 0x100800;
        sub_0803ED98(gUnk_030019AC, r, 3);
        gUnk_030019AC->x34--;
        sub_080410B4(gUnk_030019AC->x3D, 0x10, 0);
        gUnk_03000428 = 0xF0;
        if ((s8)gUnk_030019AC->x34 > 0) {
            gUnk_03001A1C |= 0x10000000;
            if ((s8)gUnk_030019AC->x34 > 0)
                goto end;
        }
        gUnk_030019AC->x50 = 0x15400;
    } else {
        r = &r2;
        memset(r, 0, sizeof(*r));
        r->x00 = 0x25;
        r->x02 = 4;
        r->x1C = 0x200800;
        sub_0803ED98(gUnk_030019AC, r, 4);
        gUnk_030019AC->x34--;
        sub_080410B4(gUnk_030019AC->x3D, 0x10, 0);
        gUnk_03000428 = 0xF0;
        if ((s8)gUnk_030019AC->x34 > 0) {
            gUnk_03001A1C |= 0x10000000;
            if ((s8)gUnk_030019AC->x34 > 0)
                goto end;
        }
        gUnk_030019AC->x50 = 0x15400;
    }
end:
    gUnk_030019AC->x4C = -1;
    gUnk_030019AC->x5C &= 0xFFFFFF00;
}
