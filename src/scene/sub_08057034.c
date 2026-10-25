#include "player.h"
#include "gba.h"

struct Unk08057034s50 {
    u8 pad_00[0x50];
};

struct Unk08057034s10 {
    u8 pad_00[8];
    u32 x08;
    u32 x0C;
};

struct Unk08057034s10b {
    u8 pad_00[0x10];
};

struct Unk08057034s0C {
    u8 pad_00[0xC];
};

struct Unk08057034Z {
    u8 pad_00[0x30];
    u16 x30;
};

struct Unk08057034s9C {
    struct Unk08057034Z *t[0x26];
};

struct Unk08057034 {
    u8 pad_00[4];
    u16 x04;
    u16 pad_06;
    struct Unk08057034s50 *x08;
    u16 x0C;
    u16 pad_0E;
    struct Unk08057034s10 *x10;
    u16 x14;
    u16 pad_16;
    struct Unk08057034s10b *x18;
    u16 x1C;
    u16 pad_1E;
    struct Unk08057034s0C *x20;
    u16 x24;
    u16 pad_26;
    u32 pad_28;
    u16 x2C;
    u16 pad_2E;
    u8 *x30;
};

extern u32 gUnk_03001BE8;
extern u16 gUnk_03001C00;
extern u8 gUnk_03001C34;
extern u8 gUnk_03000DCC;
void sub_08055FB8(void *p);
void sub_08056494(void *p);
s32 sub_08033658(void);
void sub_080565C0(void *p);
void sub_080566E0(void *p);
void sub_08056774(void *p);
void sub_08029CB0(void);
void sub_080569C0(void *p);

#define ELEM(o, i) ((o)->x30 + (i) * 0x9C)

void sub_08057034(struct Unk08057034 *o)
{
    u16 i;
    for (i = 0; i < o->x04; i++)
        sub_08055FB8(&o->x08[i]);
    for (i = 0; i < o->x0C; i++) {
        struct Unk08057034s10 *e = (struct Unk08057034s10 *)(i * 16 + (u32)o->x10);
        if (gUnk_03001BE8 == e->x08) {
            sub_08056494(e);
        } else if (gUnk_03001BE8 > e->x08 || gUnk_03001BE8 < e->x0C) {
            if (gUnk_03001C34 != 0 && sub_08033658() != 0)
                gUnk_03001C34 = 0;
        }
    }
    for (i = 0; i < o->x14; i++)
        sub_080565C0(&o->x18[i]);
    for (i = 0; i < o->x1C; i++)
        sub_080566E0(&o->x20[i]);
    for (i = 0; i < o->x24; i++)
        ;
    if (gUnk_03001BE8 == *(u32 *)(ELEM(o, gUnk_03001C00) + 0x98) && gUnk_03001C00 < o->x2C - 1) {
        gUnk_03001C00++;
        sub_08056774(ELEM(o, gUnk_03001C00));
        if (ELEM(o, gUnk_03001C00)[0x94] == 3) {
            sub_08029CB0();
            gUnk_03000DCC = 1;
        }
    } else if ((s32)gUnk_03001BE8 > 0 && gUnk_03000DCC == 0) {
        REG_BLDY = 0;
        REG_BLDCNT = ((struct Unk08057034s9C *)ELEM(o, gUnk_03001C00))->t[ELEM(o, gUnk_03001C00)[0x31] * 2]->x30;
    }
    sub_080569C0(ELEM(o, gUnk_03001C00));
    gUnk_03001BE8++;
}
