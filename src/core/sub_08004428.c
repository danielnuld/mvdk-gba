#include "global.h"

struct Img {
    s32 hdr;
    u32 data[1];
};

struct Cam {
    u16 x00;
    u16 x02;
    u16 x04;
    u16 x06;
    u16 x08;
    s16 x0A;
};

extern u8 gUnk_0807820C[];
extern s8 gUnk_03000BB4;
extern u16 gUnk_03001720;
extern u16 gUnk_0300170C;
extern u16 gUnk_030012A4;
extern u16 gUnk_030012EC;
extern u16 gUnk_030012E4;

void CpuSet(const void *src, void *dst, u32 control);
void sub_08034790(void *src, void *dst, u32 c);

void sub_08004428(struct Img *p)
{
    u16 zero;
    u16 *zp = &zero;
    struct Cam *c;

    *zp = 0;
    CpuSet(&zero, *(void **)gUnk_0807820C, 0x01002006);
    if (p == 0)
        return;
    if (gUnk_03000BB4 != 0) {
        sub_08034790(p, *(void **)gUnk_0807820C, 0);
    } else if (p->hdr < 0) {
        sub_08034790(p->data, *(void **)gUnk_0807820C, 0);
    } else {
        CpuSet(p->data, *(void **)gUnk_0807820C, (u32)(p->hdr << 10) >> 11);
    }
    c = *(struct Cam **)gUnk_0807820C;
    if (c->x0A != 0) {
        gUnk_03001720 = c->x04;
        gUnk_0300170C = c->x06;
        gUnk_030012A4 = c->x00;
        gUnk_030012EC = c->x02;
        gUnk_030012E4 = c->x08;
    }
}
