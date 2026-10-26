#include "global.h"

struct T {
    u8 pad_00[0x1A];
    u8 x1A;
    u8 pad_1B[9];
    s8 x24;
    u8 pad_25;
    s16 x26;
    s16 x28;
    s16 x2A;
    s8 x2C;
    s8 x2D;
    u8 pad_2E[8];
    u8 x36;
    u8 x37;
    u8 pad_38;
    u8 x39;
    u8 pad_3A[10];
    u8 x44;
    u8 x45;
    u8 pad_46[2];
    s16 x48;
    s16 x4A;
};

extern s32 gUnk_03000824;
extern s32 gUnk_03000820;
extern struct { u8 x00; u8 x01; } *gUnk_03001F10;
extern struct T *gUnk_03001F28;
extern void (*gUnk_03001EFC)(struct T *, s32, s32, s32);
extern s32 gUnk_08B39C1C[][0x40];

void sub_08072C74(struct T *p, s32 a, s32 b)
{
    s32 saved;
    u32 m = p->x36;
    u32 d = p->x1A;
    s32 lim = p->x2A;
    s32 pos = p->x26;

    d = (d & 0xF0) ? (d >> 4) : -(d & 0xF);
    m <<= 2;
    if (gUnk_03000824) {
        if (lim != 0) {
            if (pos < lim) {
                pos += m;
                if (pos >= lim) {
                    pos = lim;
                    lim = 0;
                }
            } else {
                pos -= m;
                if (pos <= lim) {
                    pos = lim;
                    lim = 0;
                }
            }
        }
        p->x2A = lim;
        p->x26 = pos;
        p->x28 = pos;
        p->x2C += d;
        if (p->x2C < 0)
            p->x2C = 0;
        else if (p->x2C > 0x40)
            p->x2C = 0x40;
        p->x24 = p->x2C;
    }
    saved = p->x2D;
    if (!(gUnk_03001F10->x01 & 0x10))
        p->x2D = 0x20;
    gUnk_03001F28 = p;
    gUnk_03001EFC(p, a, b, gUnk_03000820 == 0);
    p->x2D = saved;
}
