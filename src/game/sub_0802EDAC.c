#include "global.h"

struct Obj {
    u8 pad0[8];
    u8 x8;
    u8 x9;
    u8 pad[1];
    u8 xB;
    u16 xC;
};
struct E {
    u8 pad[4];
    u32 x4;
    u8 pad8[4];
    u32 xC;
};
struct H {
    struct Obj *p[12];
};
struct Cur {
    struct E *e;
    u32 x4;
    u32 x8;
    u32 xC;
    u16 x10;
    u16 x12;
    u32 x14;
    u32 x18;
    u8 x1C;
    u8 x1D[3];
    u32 x20;
};

extern struct H *gUnk_0807CA98;
extern struct Cur gUnk_03000B90;
void CpuSet(void *src, void *dst, u32 ctrl);
void sub_0800F6EC(u8 a, u8 b);
void sub_08034790(void *a, void *b, u32 c);
u8 *sub_08071F8C(u32 a);
u32 sub_08071F78(u32 a);
u32 sub_08071F64(u32 a);

void sub_0802EDAC(s32 i)
{
    struct Obj *o = gUnk_0807CA98->p[i];
    u8 *q;
    s32 k;

    sub_0800F6EC(o->x8, o->x9);
    CpuSet(gUnk_03000B90.e, (u8 *)gUnk_0807CA98 + 0x34, 10);
    gUnk_03000B90.e = (struct E *)((u8 *)gUnk_0807CA98 + 0x34);
    gUnk_03000B90.e->x4 = (u32)o + 0x34;
    gUnk_03000B90.e->xC = 0xe0;
    gUnk_03000B90.x20 = 0;
    if (o->xB == 0) {
        sub_08034790((u8 *)o + (o->xC + 0x34), (u8 *)gUnk_03000B90.e + 0x14, 0);
        gUnk_03000B90.x14 = (u32)gUnk_0807CA98 + 0x48;
        gUnk_03000B90.x1D[0] = 0;
        gUnk_03000B90.x1D[1] = 0;
        gUnk_03000B90.x1D[2] = 0;
        gUnk_03000B90.x18 = 0x7f;
    } else {
        q = sub_08071F8C(o->xB - 1);
        gUnk_03000B90.x14 = sub_08071F78(o->xB - 1);
        for (k = 0; k < 3; k++) gUnk_03000B90.x1D[k] = q[k];
        gUnk_03000B90.x18 = sub_08071F64(o->xB - 1);
    }
}
