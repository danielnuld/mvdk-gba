/* NONMATCHING: values and order right; ROM keeps a zero in sb and one pointer spilled to [sp,#8]; ours differs in allocation
 * The ROM keeps 0xA0 (both sub_08038DF4 calls) in sl and 0x10A in r8; moving i = 0 to the top: worse (668). */
#include "gameworld.h"

struct World3 {
    u8 pad_00[4];
    struct Player *x04;
    u8 pad_08[0x100];
    s16 ax;
    s16 ay;
    s16 bx;
    s16 by;
    u8 x110;
    u8 x111;
    u8 x112;
    u8 pad_113;
    u32 x114;
    u8 x118;
    u8 x119;
    u16 x11a;
    s16 x11c;
    u8 x11e;
    u8 pad_11f;
    s32 px[12];
    s32 py[12];
    s32 ex;
    s32 ey;
    s32 fx;
    s32 fy;
    u8 pad_190[0x14];
    s32 x1a4;
    s32 x1a8;
    u8 x1ac;
    u8 x1ad;
    u8 x1ae;
    u8 pad_1af;
    u8 x1b0;
    u8 x1b1;
    u8 x1b2;
    u8 x1b3;
    u16 x1b4;
    u8 x1b6;
    u8 pad_1b7;
};

extern struct World3 *gUnk_030006E4;
extern const u8 gUnk_08665886[];
extern const u8 gUnk_08665844[];
extern u16 gUnk_03001D60;

void *sub_08034854(u32 size);
u32 sub_0804A244(void);
u8 sub_08038DF4(u32, u32, u32, u16, u16, u32);
void sub_0806B600(void);

void sub_08067254(void)
{
    struct World3 *w;
    s16 *a, *b, *c, *d;
    u32 i;
    struct Player *q;
    struct World3 **gp;

    gUnk_030006E4 = sub_08034854(0x1B8);
    gUnk_030006E4->ax = 0x20;
    gUnk_030006E4->ay = 0x80;
    sub_08038DF4(0xC, 0x87, 0, gUnk_030006E4->ax - 0x10, 0xA0, 0);
    gUnk_030006E4->x1b2 = sub_0804A244() % 10;
    gUnk_030006E4->bx = 0xB0;
    gUnk_030006E4->by = 0x80;
    sub_08038DF4(0xD, 0x88, 0, gUnk_030006E4->bx + 0x30, 0xA0, 0);
    gUnk_030006E4->x11e = 0;
    w = gUnk_030006E4;
    a = &w->ax;
    b = &w->ay;
    w->px[0] = (*a + 10) << 8;
    w->py[0] = (*b - 8) << 8;
    w->px[1] = (*a + 24) << 8;
    w->py[1] = *b << 8;
    w->px[2] = (*a + 22) << 8;
    w->py[2] = (*b - 7) << 8;
    w->px[3] = (*a + 36) << 8;
    w->py[3] = (*b + 1) << 8;
    w->px[4] = (*a + 34) << 8;
    w->py[4] = (*b - 6) << 8;
    w->px[5] = (*a + 48) << 8;
    w->py[5] = (*b + 2) << 8;
    w->ex = (*a + 48) << 8;
    w->ey = (*b - 8) << 8;
    c = &w->bx;
    d = &w->by;
    w->px[6] = (*c - 10) << 8;
    w->py[6] = (*d - 8) << 8;
    w->px[7] = (*c - 8) << 8;
    w->py[7] = *d << 8;
    w->px[8] = (*c - 22) << 8;
    w->py[8] = (*d - 7) << 8;
    w->px[9] = (*c - 20) << 8;
    w->py[9] = (*d + 1) << 8;
    w->px[10] = (*c - 34) << 8;
    w->py[10] = (*d - 6) << 8;
    w->px[11] = (*c - 32) << 8;
    w->py[11] = (*d + 2) << 8;
    w->fx = (*c - 48) << 8;
    w->fy = (*b - 8) << 8;
    gUnk_030006E4->x1b6 = sub_0804A244() % 3;
    gUnk_030006E4->x110 = 0;
    gUnk_030006E4->x111 = gUnk_08665886[0];
    gUnk_030006E4->x112 = 1;
    gUnk_030006E4->x11a = 0;
    gUnk_030006E4->x1ae = 0;
    gUnk_030006E4->x119 = 0;
    gUnk_030006E4->x1b0 = 0;
    gUnk_030006E4->x1b1 = 0;
    gUnk_030006E4->x1b3 = 0;
    gUnk_030006E4->x1b4 = 0;
    sub_08038DF4(0xFF, 0x26, 0, 0x78, 0x90, 0);
    i = 0;
    if (gPlayer->x00 == 0x26) {
        gUnk_030006E4->x04 = gPlayer;
        gp = &gUnk_030006E4;
    } else {
        do {
            i = (i + 1) & 0xFF;
            q = &gPlayer[i];
        } while (q->x00 != 0x26);
        gUnk_030006E4->x04 = q;
        gp = &gUnk_030006E4;
    }
    (*gp)->x114 = *(u32 *)(gUnk_08665844 + 4);
    (*gp)->x118 = gUnk_08665844[0] - 1;
    (*gp)->x11c = 10;
    gUnk_03001D60 = 0;
    (*gp)->x1a8 = 0;
    (*gp)->x1a4 = 0;
    sub_0806B600();
    (*gp)->x1ac = 0;
    (*gp)->x1ad = 0;
}
