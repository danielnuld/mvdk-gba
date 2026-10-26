/* NONMATCHING: registers (q lands in r7, dst/hdr in r6/r5; ROM r5/r7/r6) and the 0x108+idx*4 add order in the second half */
#include "global.h"

struct Pos {
    s32 x;
    s32 y;
};

struct Ctx {
    u8 pad[0x48];
    u32 x48;
    u32 x4C;
};

extern s8 gUnk_03000BB4;
extern u8 gUnk_03000B80;
extern struct Pos gUnk_080763FC;
extern struct Ctx gUnk_0885A088;
extern u8 *gUnk_03000104;
extern s8 gUnk_0300010C;
extern s8 gUnk_0300010D;
extern s8 gUnk_0300010E;

void sub_080064D4(struct Pos *, u32, u32, u32);

void sub_08029A80(void)
{
    struct { struct Pos a; struct Pos b; } L;
    struct Pos *q = &L.b;
    u32 n;
    u32 cnt;
    u32 dst;
    u32 hdr;
    u8 *t;

    if (gUnk_03000BB4 == 0) {
        if (gUnk_03000B80 <= 1) {
            L.a = gUnk_080763FC;
            n = 8;
            dst = gUnk_0885A088.x48;
            hdr = *(u32 *)(gUnk_03000104 + 0x170);
            if ((s8)gUnk_03000B80 == 1) {
                L.a.x++;
                n = 7;
            }
            if (n != 0) {
                cnt = n;
                do {
                    sub_080064D4(&L.a, hdr, dst, 5);
                    cnt--;
                    L.a.x += 2;
                } while (cnt != 0);
            }
        }
    }
    L.b.x = 7;
    q->y = 2;
    t = gUnk_03000104;
    sub_080064D4(q, *(u32 *)(t + 0x108 + gUnk_0300010C * 4), gUnk_0885A088.x4C, 5);
    L.b.x += 2;
    t = gUnk_03000104;
    sub_080064D4(q, *(u32 *)(t + 0x108 + gUnk_0300010D * 4), gUnk_0885A088.x4C, 5);
    if (gUnk_0300010E != 0) {
        L.b.x++;
        sub_080064D4(q, *(u32 *)(gUnk_03000104 + 0x168), gUnk_0885A088.x4C, 5);
    }
}
