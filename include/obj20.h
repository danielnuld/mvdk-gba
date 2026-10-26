#ifndef OBJ20_H
#define OBJ20_H

#include "player.h"

struct World {
    struct Player *x00;
    u8 pad_04[4];
    struct Player *x08;
    struct Player *x0C;
    u8 pad_10;
    u8 x11;
    u8 x12;
    u8 pad_13[0x55];
    u8 x68;
    u8 x69;
    u8 x6A;
    u8 pad_6B[5];
    u32 x70;
    u32 x74;
    u8 x78;
    u8 x79;
    u8 x7A;
    u8 x7B;
    u8 pad_7C[0xC];
    u32 x88;
    u8 pad_8C[0x7C];
    s16 x108;
    s16 x10A;
    s16 x10C;
    s16 x10E;
    u8 pad_110[0xC];
    u16 x11C;
    u8 pad_11E[0x8E];
    u8 x1AC;
    u8 x1AD;
    u8 pad_1AE[4];
    u8 x1B2;
};

struct Tbl {
    u8 b[0xAF0];
};

extern u32 gUnk_03001938;
extern u8 gUnk_0866587C[];
extern struct World *gUnk_030006E4;
extern struct Tbl gUnk_086660E0[];

void sub_0804A748(u8 *list, struct Player *p, s16 a, u8 b, u8 c, struct Tbl *e);

/* call sub_0804A748 for the object with action list `id`, table row w->OFF (OFF: x1AC for the 0x87 object, x1AD otherwise) */
#define OBJ20_CALL(id, off)     do {         struct World *w = gUnk_030006E4;         sub_0804A748((u8 *)w + 0x18, o, id, o->x40, w->x11, &gUnk_086660E0[w->off]);     } while (0)

s32 sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);

#endif
