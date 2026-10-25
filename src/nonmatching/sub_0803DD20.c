/* NONMATCHING: same control flow and instructions, these remain:
 * - the first COPY_FLAG after "l = *lp": ROM keeps the bit constant in r3 and l in r2, here r2/r3 swapped plus an
 *   extra copy;
 * - "p->x50 -= p->x32" after sub_0803D96C: ldrsh index register r0 in ROM, r2 here;
 * - OAM x store: ROM masks the 9 bits with "lsls #0x17; lsrs #0x17", here "ands" with a pooled 0x1FF. */
#include "player.h"

/* p->x84: the current action set */
struct ActionList {
    u8 count;
    u8 x01;
    u8 x02;
    u8 x03;
    u16 x04;
    u8 pad_06[0x2];
    u32 x08;
    u32 x0C;
    u8 x10;
    u8 pad_11[0x3];
    u16 x14;
    u8 pad_16[0x2];
    u16 *x18;
    u16 *x1C;
    u32 x20;
};

struct Action {
    u8 pad_00[0x1C];
    u32 x1C;
    u32 x20;
};

/* p->x88: his animation frames, 0x24 bytes each, indexed by p->x02 */
struct Frame {
    u8 x00;
    u8 x01;
    s8 x02;
    u8 x03;
    u8 pad[0x20];
};

/* +0x7C: his OAM attributes 0 and 1 */
struct OamBits {
    u16 y:8;
    u16 affine:2;
    u16 objMode:2;
    u16 mosaic:1;
    u16 bpp:1;
    u16 shape:2;
    u16 x:9;
    u16 unused:3;
    u16 hflip:1;
    u16 vflip:1;
    u16 size:2;
};

extern u16 gUnk_03001A3C;
extern u8 gUnk_030019F0;
extern struct Player *gUnk_030019AC;
extern u16 gUnk_03001984;

void sub_0803D96C(struct Player *);
void sub_0803D800(struct Player *);
void sub_0803D910(struct Player *);

#define LIST(p) ((struct ActionList *)(p)->x84)
#define FRAME(p) (((struct Frame *)(p)->x88)[(p)->x02])
#define OAM(p) ((struct OamBits *)&(p)->x7C)
#define X7F(p) (((u8 *)(p))[0x7F])

#define COPY_FLAG(dst, src, bit) \
    if ((src) & (bit))           \
        (dst) |= (bit);          \
    else                         \
        (dst) &= ~(bit);

void sub_0803DD20(struct Player *p, struct ActionList **lp, struct Action *a)
{
    struct ActionList *l;
    u32 h;

    if (p->x00 == 0)
        gUnk_03001A3C = 0;
    h = LIST(p)->x20;
    if (h == 0)
        h = p->x64;
    p->hitbox = h;
    p->x4C = -1;
    p->x18 = p->x;
    p->x1C = p->y;
    p->x03 = LIST(p)->x03;
    p->x56 = LIST(p)->x04;
    p->x58 = p->x56 >> 5;
    p->x5A = p->x56 >> 2;
    if (LIST(p)->x10 <= 3)
        p->x40 = LIST(p)->x10;
    if (!(LIST(p)->x08 & 0x80000000) && (a == NULL || !(a->x20 & 8)))
        p->x54 = 0;
    if (LIST(p)->x08 & 0x20000000)
        X7F(p) |= 0x20;
    if (LIST(p)->x08 & 0x10000000)
        X7F(p) |= 0x10;
    p->x0C &= ~1;
    COPY_FLAG(p->x5C, LIST(p)->x08, 0x200000);
    COPY_FLAG(p->x5C, (*lp)->x08, 0x100000);
    l = *lp;
    COPY_FLAG(p->x5C, l->x08, 0x400000);
    COPY_FLAG(p->x5C, l->x08, 0x4000000);
    COPY_FLAG(p->x5C, l->x08, 0x2000);
    COPY_FLAG(p->x60, l->x0C, 0x2000000);
    COPY_FLAG(p->x5C, l->x08, 0x40000);
    p->x0C &= 0xB1;
    COPY_FLAG(p->x60, l->x0C, 1);
    COPY_FLAG(p->x60, l->x0C, 0x100);
    COPY_FLAG(p->x60, l->x0C, 0x20000000);
    COPY_FLAG(p->x60, l->x0C, 0x200);
    COPY_FLAG(p->x60, l->x0C, 0x1000);
    COPY_FLAG(p->x5C, l->x08, 0x800000);
    COPY_FLAG(p->x60, l->x0C, 0x10000);
    COPY_FLAG(p->x60, l->x0C, 0x8000);
    if (LIST(p)->x14 == 0) {
        p->x32 = 0;
        p->x30 = 0;
    } else if (LIST(p)->x08 & 0x1000000) {
        if (p->x00 == 0) {
            sub_0803D96C(p);
        } else {
            if ((s8)p->x40 == 0)
                p->x30 = -LIST(p)->x18[p->x08];
            else
                p->x30 = LIST(p)->x18[p->x08];
            p->x32 = -LIST(p)->x1C[p->x08];
            p->x50 += p->x32;
        }
        p->x50 -= p->x32;
        if (p->x3D == gUnk_030019F0)
            gUnk_030019AC->x36 = p->x30;
    } else {
        if (p->x00 == 0)
            sub_0803D800(p);
        else
            sub_0803D910(p);
        p->x50 -= p->x32;
    }
    if (p->x00 == 0)
        gUnk_03001984 = 0;
    if (p->x02 > p->x03 - 1)
        p->x02 = 0;
    if (!(a->x1C & 0x200))
        p->x3C = FRAME(p).x01;
    if ((s8)(X7F(p) << 3) < 0)
        OAM(p)->x = (p->x >> 8) - FRAME(p).x02;
    else
        OAM(p)->x = (p->x >> 8) + FRAME(p).x02;
    OAM(p)->y = (p->y >> 8) + FRAME(p).x03;
}
