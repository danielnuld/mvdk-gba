#include "player.h"

struct Unk84 {
    u8 pad_00[0xC];
    u32 x0C;
    u8 pad_10[0x10];
    s16 *x20;
};

struct Unk28 {
    u16 x00;
    u16 x02;
    u8 pad_04[0x18];
    u32 x1C;
    u8 pad_20[0x8];
};

extern u32 gUnk_03001A5C;
extern u8 gUnk_03001A38;
extern u8 gUnk_0300194C;
extern u8 gUnk_030019FC;

u32 sub_080066FC(s32 *box, u32, u32, u32);
void sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_0803ED98(struct Player *, struct Unk28 *, u32);
void *memset(void *, int, u32);

u32 sub_0803B4BC(u32 unused, struct Player *p)
{
    s32 box[4];
    struct Unk28 a;
    struct Unk28 b;
    s16 *hb;
    u32 r;

    hb = ((struct Unk84 *)p->x84)->x20;
    if (hb == NULL)
        hb = (s16 *)p->x64;
    p->x0E = gUnk_03001A5C & 0xF;
    box[0] = p->x + hb[2];
    box[2] = p->x + hb[3];
    box[1] = p->y + hb[0];
    box[3] = (p->y + hb[1]) & 0xFFFFFF00;
    r = sub_080066FC(box, 0, 0x100, 0);
    gUnk_03001A5C = r & 0x7F;
    if (gUnk_03001A5C != 0 && gUnk_03001A38 == 0) {
        if (gUnk_03001A5C == 1) {
            p->x0F = 1;
        } else if (gUnk_03001A5C == 6) {
            gUnk_03001A5C = r;
        } else if (gUnk_03001A5C == 2 && !(((struct Unk84 *)p->x84)->x0C & 0x1000000)) {
            sub_08071990(5, 8, 0x10, 0x40, 0, 0x80, 0);
            if ((s8)p->x40 == 0) {
                memset(&a, 0, sizeof(a));
                a.x02 = 0x48;
                a.x1C = 0x100800;
                sub_0803ED98(p, &a, 0x48);
            } else {
                memset(&b, 0, sizeof(b));
                b.x02 = 0x4A;
                b.x1C = 0x200800;
                sub_0803ED98(p, &b, 0x4A);
            }
            p->x48 = -1;
            return 1;
        }
        gUnk_0300194C = 0;
        if (gUnk_03001A5C == 0xC) {
            p->x36 = 0xC0;
            if (gUnk_030019FC != 0)
                gUnk_030019FC--;
            else if ((s8)p->x40 == 1)
                gUnk_030019FC = 0;
            else
                gUnk_030019FC = 8;
        } else if (gUnk_03001A5C == 0xD) {
            p->x36 = 0xFF40;
            if (gUnk_030019FC != 0)
                gUnk_030019FC--;
            else if ((s8)p->x40 == 0)
                gUnk_030019FC = 0;
            else
                gUnk_030019FC = 8;
        } else {
            gUnk_030019FC = 0;
        }
    }
    return 0;
}
