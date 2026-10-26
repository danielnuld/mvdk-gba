/* NONMATCHING: registers only; ROM keeps the first table pointer in r2 and a short-lived &gUnk_03000B58 in r1, ours shares the address in r4 across the calls, and the DISPCNT store swaps r0/r1 */
#include "global.h"

struct Arg {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
};

struct Obj {
    u32 x00;
    u8 pad_04[0xC];
    u32 x10;
};

struct Pair {
    u8 pad_00[0x30];
    u16 x30;
    u16 x32;
    u16 x34;
};

struct Cam {
    u8 pad_00[0xA];
    s16 x0A;
};

extern s8 gUnk_03000B80;
extern s8 gUnk_03000B58;
extern u32 gUnk_030002FC;
extern u32 gUnk_03000BE0;
extern u32 gUnk_030002F0;
extern u8 gUnk_030002F4;
extern s16 gUnk_030002F8;
extern struct Obj *gUnk_03000300;
extern struct Pair gUnk_0882B4C4;
extern struct Cam gUnk_03001730;
extern const u32 gUnk_080A86A4[];
extern const u32 gUnk_080A86BC[];
extern const u32 gUnk_080A8674[];
extern const u32 gUnk_080A868C[];

void *sub_08034854(u32);
void sub_08034898(u32);
s32 sub_08071FE4(void);
void sub_0807204C(u32, u32, u32);
void sub_08032F24(void *, u32);
u32 sub_08037230();
u32 sub_08006968(u32);
void sub_08032788(u32, u32);
u32 sub_08071990(u32, u32, u32, u32, u32, u32, u32);
void sub_08040FC0(s32, s32);
void sub_080379BC(u32, u32);
void sub_08029CDC(u16, u16, u16);
void CpuSet(const void *, void *, u32);

void sub_08037050(void)
{
    struct Arg a;
    u16 z;
    const u32 *tbl;
    s32 id;
    u32 r;

    sub_08034898(0);
    if (sub_08071FE4() != 0xB)
        sub_0807204C(0xB, 0x80, 1);
    gUnk_030002FC = (u32)sub_08034854(0x10);
    gUnk_03000BE0 = 0;
    a.a = 0;
    a.b = 0;
    if (gUnk_03000B80 == 0 || gUnk_03000B80 == 4)
        tbl = gUnk_080A86A4;
    else
        tbl = gUnk_080A86BC;
    a.c = tbl[gUnk_03000B58];
    a.d = tbl[gUnk_03000B58];
    sub_08032F24(&a, 3);
    sub_08037230();
    *(u16 *)0x04000000 = 0x1840;
    if (gUnk_03000B80 == 0 || gUnk_03000B80 == 4) {
        gUnk_030002F0 = sub_08006968(gUnk_080A86A4[gUnk_03000B58]);
        sub_08032788(gUnk_080A8674[gUnk_03000B58], 3);
    } else {
        gUnk_030002F0 = sub_08006968(gUnk_080A86BC[gUnk_03000B58]);
        sub_08032788(gUnk_080A868C[gUnk_03000B58], 1);
        sub_08032788(gUnk_080A8674[gUnk_03000B58], 2);
    }
    id = gUnk_03000B58;
    if (id == 0) {
        gUnk_030002F4 = 1;
        r = sub_08071990(0xEA, 0xC, 0x10, 0x40, id, 0x80, id);
        gUnk_03000300->x10 = r;
        sub_08040FC0(r, gUnk_03000300->x00);
        sub_08071990(0xA8, 8, 0x10, 0x40, id, 0x80, id);
        sub_080379BC(1, 0);
    } else {
        gUnk_030002F4 = 0;
        sub_080379BC(1, 0);
        sub_080379BC(0, 0x16);
    }
    sub_08029CDC(gUnk_0882B4C4.x30, gUnk_0882B4C4.x32, gUnk_0882B4C4.x34);
    z = 0;
    CpuSet(&z, &gUnk_03001730, 0x01000008);
    gUnk_030002F8 = -0x3200;
    gUnk_03001730.x0A = gUnk_030002F8 >> 8;
}
