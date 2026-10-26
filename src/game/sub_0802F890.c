#include "global.h"

struct E {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 d[8];
};

struct TE {
    u32 x0;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 x7;
};

struct T {
    s32 n;
    struct TE ent[1];
};

struct P {
    struct E e[4];
    struct T *x50;
};

struct Reg {
    u8 pad[4];
    u16 x4;
};

extern s8 gUnk_03000DE4;
extern s8 gUnk_03000DE0;
extern s8 gUnk_03000DF0;
extern s8 gUnk_03000DEC;
extern s8 gUnk_03000DDC;
extern u8 gUnk_03000DD4;
extern struct Reg gUnk_03001730;

void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0802F9D8(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void sub_0802FB60(u8 *d, u32 a, u32 b, u32 c, u32 e, u32 f, u32 g);

void sub_0802F890(struct P *p, u32 a, u32 b, u32 c)
{
    s32 i;

    if (gUnk_03000DE4) {
        if (gUnk_03000DE0 <= 4) {
            gUnk_03000DE0++;
        } else if (gUnk_03000DF0 <= 0xb) {
            gUnk_03000DE0 = 0;
            gUnk_03000DF0++;
            gUnk_03000DEC ^= 1;
            if (gUnk_03000DEC == 1) {
                gUnk_03001730.x4 = 0x100;
                sub_08071990(0x19, 8, 0x10, 0x40, 0, 0x80, 0);
            } else {
                gUnk_03001730.x4 = 0;
            }
        } else if (gUnk_03000DDC == 1) {
            gUnk_03000DD4 = 1;
        }
    }
    for (i = 0; i < p->x50->n; i++) {
        u32 col = 6;
        struct TE *ent = &p->x50->ent[i];

        if (ent->x0 != 0) {
            sub_0802F9D8(ent->x0, ent->x4, ent->x5, a, b, c, col);
        }
        if (gUnk_03000DE4 && gUnk_03000DEC && (u8)(ent->x7 - 3) <= 1) {
            col = 8;
        }
        sub_0802FB60(p->e[i].d, ent->x6, ent->x5, a, b, c, col);
    }
}
