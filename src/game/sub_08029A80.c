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
struct Res { u8 pad[0x108]; u32 x108[0x20]; };
extern struct Res *gUnk_03000104;
extern s8 gUnk_0300010C;
extern s8 gUnk_0300010D;
extern s8 gUnk_0300010E;

void sub_080064D4(struct Pos *, u32, u32, u32);

void sub_08029A80(void)
{
    struct { struct Pos a; struct Pos b; } L;
    struct Pos *q;
    u32 n;
    u32 cnt;
    u32 dst;
    u32 hdr;

    if (gUnk_03000BB4 == 0) {
        if (gUnk_03000B80 <= 1) {
            L.a = gUnk_080763FC;
            n = 8;
            dst = gUnk_0885A088.x48;
            hdr = gUnk_03000104->x108[0x1A];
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
    q = &L.b;
    L.b.x = 7;
    q->y = 2;
    sub_080064D4(q, gUnk_03000104->x108[gUnk_0300010C], gUnk_0885A088.x4C, 5);
    L.b.x += 2;
    sub_080064D4(q, gUnk_03000104->x108[gUnk_0300010D], gUnk_0885A088.x4C, 5);
    if (gUnk_0300010E != 0) {
        L.b.x++;
        sub_080064D4(q, gUnk_03000104->x108[0x18], gUnk_0885A088.x4C, 5);
    }
}
