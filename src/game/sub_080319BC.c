#include "global.h"

extern u8 gUnk_03000280[];
extern u8 gUnk_0807DC8C[];

void sub_08031804(u32, u32, u32);
void CpuSet(void *, void *, u32);

void sub_080319BC(u32 a, u32 *b, u32 c)
{
    u8 *p;
    u16 *q;
    u16 *end;
    u32 mul;
    u32 len;
    u32 n;
    u32 sz;
    u32 dst;

    if (*(u32 *)gUnk_03000280 != 0 && c == *(u16 *)(*(u8 **)gUnk_0807DC8C + 8)) {
        sub_08031804(a, 0, 1);
        sub_08031804(b[0], *((u8 *)b + 0xb), 2);
        p = *(u8 **)gUnk_0807DC8C;
        n = *(u16 *)(p + 0x26);
        if (n != 0) {
            p += n;
            len = *(u16 *)p;
            mul = *(u16 *)(p + 2);
            q = (u16 *)(p + 4);
            if (len != 0) {
                end = (u16 *)((u8 *)q + len);
                while (q < end) {
                    sz = *q;
                    sz *= mul;
                    q++;
                    dst = *q;
                    q++;
                    dst *= mul;
                    if (sz != 0) {
                        CpuSet(q, (void *)(dst + 0x5000000), (sz << 10) >> 11);
                    }
                    q = (u16 *)((u8 *)q + sz);
                }
            }
        }
    }
}
