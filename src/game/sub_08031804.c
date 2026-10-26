#include "global.h"

struct Hdr {
    u8 pad0[0x2C];
    u16 x2C;
    u8 pad2E[10];
    u16 x38[4];
    u32 x40[4];
    u32 x50[4];
};

extern u8 gUnk_0807DC8C[];

void sub_0801B430(void *, void *, u32, u32);
void CpuSet(void *, void *, u32);

static inline u16 *blit(u16 *q, u32 dst)
{
    u32 len = *q;
    u32 mul = q[1];
    u16 *end;
    u32 sz;
    u32 r;

    q += 2;
    if (len == 0) {
        return q;
    }
    end = (u16 *)((u8 *)q + len);
    if (dst == 0) {
        return end;
    }
    while (q < end) {
        sz = *q;
        sz *= mul;
        q++;
        r = *q;
        q++;
        r *= mul;
        if (sz != 0) {
            CpuSet(q, (void *)(dst + r), (sz << 10) >> 11);
        }
        q = (u16 *)((u8 *)q + sz);
    }
    return end;
}

void sub_08031804(struct Hdr *h, s32 i, s32 c)
{
    u8 *base;
    u16 off;
    u16 *tbl;
    u8 *p;
    u16 *q;
    u32 j;

    base = *(u8 **)gUnk_0807DC8C;
    i *= 2;
    tbl = (u16 *)(base + 0x1C);
    off = *(u16 *)((u8 *)tbl + i);
    if (off != 0) {
        p = base + off;
        q = blit((u16 *)p, h->x50[c] + (h->x2C * 0x40));
        for (j = 0; j <= 3; j++) {
            q = blit(q, h->x40[j]);
        }
        if (*q != 0) {
            u32 n = 0x40;
            if ((h->x38[c] & 0x80) == 0) {
                n = 0x20;
            }
            sub_0801B430(q + 2, p, h->x50[c] + (h->x2C * 0x40), n);
        }
    }
}
