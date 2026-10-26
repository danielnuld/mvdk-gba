/* NONMATCHING: same code, but buf/len swap registers (ROM: len=r7, buf=r8; ours: buf=r7, len=r8) */
#include "../sound/snd.h"

extern void (*gUnk_03001EE0)(void *);
extern void (*gUnk_03001EF8)(void *, void *, void *, u32);
extern u32 gUnk_03001F00;
extern u32 gUnk_03001F04;
extern u32 gUnk_03001F08;

u32 sub_080736A0(void *, void *, u32);
void sub_080714B8(struct SndV *, void *, u32);

void sub_08071800(void)
{
    u32 idx;
    void *buf;
    void *out;
    void *out2;
    u32 t0;
    u32 i;
    u32 len;

    if (gUnk_03001F10 == 0)
        return;
    if (gUnk_03001F10->flags & 1)
        return;
    if (gUnk_03001F10->flags & 8)
        return;
    idx = gUnk_03001F10->x05;
    buf = (void *)(0x6D0 + (u32)gUnk_03001F10);
    out = (u8 *)gUnk_03001F10 + 0x10 + idx * 0x240;
    out2 = (u8 *)out + 0x120;
    t0 = gUnk_03001F00;
    len = 0x120;
    gUnk_03001F10->flags |= 8;
    gUnk_03001EE0(buf);
    if (*(s16 *)((u8 *)gUnk_03001F10 + 0x14BA) != -1 && *(u32 *)PLAYER != 0) {
        i = 0;
        do {
            i += sub_080736A0(PLAYER, (u32 *)buf + i, len - i);
        } while (i < len);
    }
    for (i = 0; i < gUnk_03001F10->count; i++) {
        struct SndV *v = &gUnk_03001F10->v[i];

        if ((v->x00 & 3) != 0 && (v->x00 & 1) != 0)
            sub_080714B8(v, buf, len);
    }
    gUnk_03001EF8(buf, out, out2, len);
    gUnk_03001F10->x08 = idx;
    idx++;
    if (idx > 2)
        idx = 0;
    gUnk_03001F10->x05 = idx;
    gUnk_03001F04 = gUnk_03001F00 - t0;
    gUnk_03001F08 += gUnk_03001F04;
    gUnk_03001F10->flags &= 0xF7;
}
