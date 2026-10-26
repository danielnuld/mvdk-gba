#ifndef OBJ19_H
#define OBJ19_H

#include "player.h"

/* one step of a script: x00 = the opcode, x02 = its duration */
struct Obj19Step {
    u8 x00;
    u8 x01;
    u16 x02;
};

/* 8-byte script header: its steps and the step count */
struct Obj19Script {
    struct Obj19Step *x00;
    u8 x04;
    u8 pad05[3];
};

/* the animation list state at +0x18 of the context (same shape as gUnk_03001C50 of type 0x0B) */
struct Obj19List {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 pad03[5];
    u32 x08;
    u32 x0C;
    u8 x10;
    u8 x11;
    u8 x12;
    u8 x13;
    u8 pad14[0xC];
    u32 x20;
    u8 pad24[0x4];
};

/* an animation entry (0x38 bytes) */
struct Obj19Anim {
    u32 x00;
    u32 x04;
    struct OamData *x08;
    u32 x0C;
    u16 x10;
    u16 x12;
    u8 x14;
    u8 x15;
    u8 x16;
    u8 x17;
    u32 x18;
    u32 x1C;
    u32 x20;
    u32 x24;
    u32 x28;
    u32 x2C;
    u32 x30;
    u32 x34;
};

struct Obj19Desc {
    u8 pad00[6];
    u16 x06;
};

/* the player as the 0x19 group sees it (x34 signed: the stage-row index) */
struct Obj19Mario {
    u8 pad00[4];
    s16 x04;
    u8 pad06[0x2E];
    s8 x34;
    u8 pad35[0x1F];
    s16 x54;
};

struct Obj19Spawn {
    u8 x00;
    u8 pad01;
    u16 x02;
    u8 pad04[4];
};

/* a group of spawns: count and entries */
struct Obj19Wave {
    u8 x00;
    u8 pad01[3];
    struct Obj19Spawn *x04;
};

/* a stage's wave table row (8 bytes): wave count and the waves */
struct Obj19Row {
    u8 x00;
    u8 pad01[3];
    struct Obj19Wave *x04;
};

/* the context pointed to by gUnk_030006E4 (the 0x19 group's owner) */
struct Obj19Ctx {
    struct Obj19Mario *x00;
    struct Player *x04;
    struct Player *x08;
    struct Player *x0C;
    u8 x10;
    u8 x11;
    u8 pad12[6];
    struct Obj19List x18;
    u8 pad40[0xC8];
    s16 x108;
    s16 x10A;
    s16 x10C;
    s16 x10E;
    u8 pad110[3];
    u8 x113;
    struct Obj19Wave *x114;
    u8 x118;
    u8 x119;
    u8 pad11A[0x92];
    u8 x1AC;
    u8 x1AD;
    u8 pad1AE[2];
    u8 x1B0;
    u8 x1B1;
    u8 x1B2;
    u8 x1B3;
    u16 x1B4;
    u8 x1B6;
};

extern struct Obj19Ctx *gUnk_030006E4;
extern struct Obj19Anim gUnk_086691BC[];
extern struct Obj19Script gUnk_086651C4[];
extern struct Obj19Anim gUnk_086660E0[][50];
void sub_0806CF2C(void);

void sub_0804A748(struct Obj19List *list, struct Player *p, s16 a, u8 b, u8 c, struct Obj19Anim *e);
void sub_0804A424(struct Player *p);
void sub_0806A3A8(struct Player *o);
void sub_0806CCF0(struct Player *o);
void sub_08071990(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
u8 sub_0806AD94(struct Player *);

#endif
