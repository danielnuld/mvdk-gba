#include "global.h"

struct Gd {
    s32 cnt;
    u16 h4[12];
    u32 x1C[12];
    u8 x4C[12];
    u8 x58[12];
    u16 x64;
    u16 x66;
};
struct H {
    u8 *p[12];
    s16 x30;
    u16 x32;
};

extern struct Gd *gUnk_0807CA94;
extern struct H *gUnk_0807CA98;
void CpuSet(void *src, void *dst, u32 ctrl);

void sub_0802EE54(void)
{
    s32 n;
    s32 i;
    u16 z;

    n = gUnk_0807CA98->x30 = gUnk_0807CA94->cnt;
    z = 0;
    CpuSet(&z, gUnk_0807CA98, 0x01000018);
    for (i = 0; i < n; i++) {
        struct Gd *g = gUnk_0807CA94;
        u8 s = g->x58[i];
        u8 d = g->x4C[i];
        gUnk_0807CA98->p[d] = (u8 *)g + (s * 0xC00 + 0x68);
    }
    gUnk_0807CA98->x32 = 0;
}
