/* NONMATCHING: registers only. Indexing gUnk_03001C18[i] (loop reversal makes off/i) puts the init after the hoisted addresses as in the ROM; left: the three hoisted global addresses get C34=ip, BE8=r6, C00=r7 (ROM C34=r6, BE8=r7, C00=ip): their pseudos are made in the order BE8, C00, C34 and tie on refs/live length. Tried: extern types, store orders, chained store, loop forms, i types. */
#include "player.h"

struct Unk08056FD8e {
    u32 x00;
    u32 x04;
    u16 x08;
    u16 x0A;
    u16 x0C;
    u16 x0E;
    u8 x10;
    u8 x11;
    u8 pad_12[2];
};

struct Unk08056FD8 {
    u8 pad_00[0x30];
    void *x30;
};

extern u8 gUnk_03001C34;
extern u32 gUnk_03001BE8;
extern u16 gUnk_03001C00;
extern struct Unk08056FD8e *gUnk_03001C18;
void sub_08056774(void *p);

void sub_08056FD8(struct Unk08056FD8 *o)
{
    s32 i;

    for (i = 0; i < 0x20; i++) {
        gUnk_03001C18[i].x00 = 0;
        gUnk_03001C18[i].x04 = 0;
        gUnk_03001C18[i].x08 = 0;
        gUnk_03001C18[i].x0A = 0;
        gUnk_03001C18[i].x0C = 0;
        gUnk_03001C18[i].x0E = 0;
        gUnk_03001C18[i].x11 = 0;
        gUnk_03001C18[i].x10 = 0;
    }
    gUnk_03001C34 = 0;
    gUnk_03001BE8 = 0;
    gUnk_03001C00 = 0;
    sub_08056774(o->x30);
}
